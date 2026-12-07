#include "../include/LastValueCache.h"

#include <algorithm>
#include <utility>

#include "../../core/include/Endpoint.h"

namespace netcom::LastValueCache {

LastValueCache::LastValueCache(Context::Context &context,
                               const Clock::Clock &clock,
                               const std::string_view name,
                               const std::string &upstreamEndpoint,
                               const std::string &downstreamEndpoint)
    : GenericWorker::GenericWorker(context, clock, name)
    , upstreamEndpoint(upstreamEndpoint)
    , downstreamEndpoint(downstreamEndpoint)
    , upstreamSocket(context, Definitions::SocketType::XSUB, std::string(name) + ".upstream")
    , downstreamSocket(context, Definitions::SocketType::XPUB, std::string(name) + ".downstream")
    , lastEnvelopes()
    , upstreamIndex(0)
    , downstreamIndex(0)
    , endpointMutex()
    , boundDownstreamEndpoint()
    , topicCount(0)
    , replayCount(0)
{}

LastValueCache::~LastValueCache()
{
    // NOTE: the thread uses the members of this class, so it must end before they are destroyed
    this->stop();
}

std::string LastValueCache::getDownstreamEndpoint() const
{
    // expose the endpoint under the lock
    const std::lock_guard<std::mutex> locker(this->endpointMutex);
    return this->boundDownstreamEndpoint;
}

size_t LastValueCache::getTopicCount() const
{
    // expose the count under the lock
    const std::lock_guard<std::mutex> locker(this->endpointMutex);
    return this->topicCount;
}

uint64_t LastValueCache::getReplayCount() const
{
    // expose the count
    return this->replayCount;
}

bool LastValueCache::openSockets(Reactor::Reactor &reactor)
{
    // upstream must open and connect
    if (this->upstreamSocket.open() != Definitions::SocketStatusType::OPENED
        || this->upstreamSocket.connect(this->upstreamEndpoint)
               != Definitions::SocketStatusType::CONNECTED) {
        return false;
    }

    // upstream must subscribe to every topic
    static constexpr uint8_t subscribeFlag = 1;
    std::vector<zmq::message_t> subscriptionFrames;
    subscriptionFrames.emplace_back(&subscribeFlag, sizeof(subscribeFlag));
    if (this->upstreamSocket.send(subscriptionFrames, true) != Definitions::SocketStatusType::SENT) {
        return false;
    }

    // downstream must open with verbose manual subscriptions and bind
    SocketOptions::SocketOptions downstreamOptions;
    downstreamOptions.xpubVerbose = true;
    downstreamOptions.xpubManual = true;
    if (this->downstreamSocket.open(downstreamOptions) != Definitions::SocketStatusType::OPENED
        || this->downstreamSocket.bind(this->downstreamEndpoint)
               != Definitions::SocketStatusType::BOUND) {
        return false;
    }

    // keep the endpoint with the port of the system
    {
        const std::lock_guard<std::mutex> locker(this->endpointMutex);
        this->boundDownstreamEndpoint = this->downstreamSocket.getLastEndpoint();
    }

    // count the replays of this run
    this->replayCount = 0;

    // watch both sockets
    this->upstreamIndex = reactor.addSocket(this->upstreamSocket);
    this->downstreamIndex = reactor.addSocket(this->downstreamSocket);

    // sockets opened successfully
    return true;
}

void LastValueCache::closeSockets()
{
    /*
     * Unbind an in-process downstream endpoint before the close.
     * NOTE: libzmq frees an in-process endpoint only a moment after the close of its socket.
     */
    if (this->downstreamSocket.getOpened() && !this->getContext().getShutDown()
        && Endpoint::isInprocEndpoint(this->downstreamSocket.getLastEndpoint())) {
        [[maybe_unused]] const Definitions::SocketStatusType unbindStatusType
            = this->downstreamSocket.unbind(this->downstreamSocket.getLastEndpoint());
    }

    // close the sockets in the thread that owns them
    this->upstreamSocket.close();
    this->downstreamSocket.close();

    // forget the cached topics
    this->lastEnvelopes.clear();

    // forget the endpoint and the count under the lock
    const std::lock_guard<std::mutex> locker(this->endpointMutex);
    this->boundDownstreamEndpoint.clear();
    this->topicCount = 0;
}

void LastValueCache::onReceivedMessage(const size_t socketIndex, std::vector<zmq::message_t> &frames)
{
    // cache and forward a publication of the upstream
    if (socketIndex == this->upstreamIndex) {
        // keep the newest envelope of the topic of a two-frame publication
        const size_t knownTopicCount = this->lastEnvelopes.size();
        if (frames.size() == 2) {
            const uint8_t *envelopeData = frames.at(1).data<uint8_t>();
            const uint8_t *envelopeEnd = envelopeData + frames.at(1).size();
            this->lastEnvelopes[frames.at(0).to_string()].assign(envelopeData, envelopeEnd);
        }

        // count a new topic under the lock
        if (this->lastEnvelopes.size() != knownTopicCount) {
            const std::lock_guard<std::mutex> locker(this->endpointMutex);
            this->topicCount = this->lastEnvelopes.size();
        }

        // forward the publication to the matching subscribers
        [[maybe_unused]] const Definitions::SocketStatusType sendStatusType
            = this->downstreamSocket.send(frames, true);
        return;
    }

    // message must come from the downstream
    if (socketIndex != this->downstreamIndex) {
        return;
    }

    // message must be one frame of a flag byte and a prefix
    if (frames.size() != 1 || frames.at(0).empty()) {
        return;
    }

    // flag must subscribe or unsubscribe
    static constexpr uint8_t subscribeFlag = 1;
    static constexpr uint8_t unsubscribeFlag = 0;
    const uint8_t flag = *frames.at(0).data<uint8_t>();
    if (flag != subscribeFlag && flag != unsubscribeFlag) {
        return;
    }

    // apply and forward an unsubscription
    const std::string prefix(frames.at(0).data<char>() + 1, frames.at(0).size() - 1);
    if (flag == unsubscribeFlag) {
        [[maybe_unused]] const Definitions::SocketStatusType unsubscribeStatusType
            = this->downstreamSocket.unsubscribe(prefix);
        [[maybe_unused]] const Definitions::SocketStatusType forwardStatusType
            = this->upstreamSocket.send(frames, true);
        return;
    }

    /*
     * Apply the subscription to the pipe of the subscriber.
     * NOTE: a manual XPUB applies it to the pipe of the message read last and sends nothing to a pipe before.
     */
    if (this->downstreamSocket.subscribe(prefix) != Definitions::SocketStatusType::OPENED) {
        return;
    }

    // replay the newest envelope of every matching topic
    std::for_each(this->lastEnvelopes.cbegin(),
                  this->lastEnvelopes.cend(),
                  [this, &prefix](
                      const std::pair<const std::string, std::vector<uint8_t>> &lastEnvelope) {
                      // topic must start with the prefix
                      if (lastEnvelope.first.compare(0, prefix.size(), prefix) != 0) {
                          return;
                      }

                      // send the cached publication to every subscriber of its topic
                      std::vector<zmq::message_t> replayFrames;
                      replayFrames.emplace_back(lastEnvelope.first.data(),
                                                lastEnvelope.first.size());
                      replayFrames.emplace_back(lastEnvelope.second.data(),
                                                lastEnvelope.second.size());
                      if (this->downstreamSocket.send(replayFrames, true)
                          == Definitions::SocketStatusType::SENT) {
                          ++this->replayCount;
                      }
                  });

    // forward the subscription upstream after the replay
    [[maybe_unused]] const Definitions::SocketStatusType forwardStatusType
        = this->upstreamSocket.send(frames, true);
}

void LastValueCache::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // the cache has no timers
}

} // namespace netcom::LastValueCache

#include "../include/LastValueCache.h"

namespace netcom::LastValueCache {

LastValueCache::LastValueCache(Context::Context &context,
                               const Clock::Clock &clock,
                               const std::string_view name,
                               const std::string &upstreamEndpoint,
                               const std::string &downstreamEndpoint)
    : GenericWorker::GenericWorker(context, clock, name)
    , upstreamEndpoint(upstreamEndpoint)
    , downstreamEndpoint(downstreamEndpoint)
    , upstreamSocket(context, Definitions::SocketType::XSUB, name)
    , downstreamSocket(context, Definitions::SocketType::XPUB, name)
    , lastEnvelopes()
    , upstreamIndex(0)
    , downstreamIndex(0)
    , endpointMutex()
    , boundDownstreamEndpoint()
    , topicCount(0)
    , replayCount(0)
{
    // NETCOM_STUB
}

LastValueCache::~LastValueCache()
{
    // NETCOM_STUB
}

std::string LastValueCache::getDownstreamEndpoint() const
{
    // NETCOM_STUB
    return std::string();
}

size_t LastValueCache::getTopicCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t LastValueCache::getReplayCount() const
{
    // NETCOM_STUB
    return 0;
}

bool LastValueCache::openSockets([[maybe_unused]] Reactor::Reactor &reactor)
{
    // NETCOM_STUB
    return false;
}

void LastValueCache::closeSockets()
{
    // NETCOM_STUB
}

void LastValueCache::onReceivedMessage([[maybe_unused]] const size_t socketIndex,
                                       [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void LastValueCache::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

} // namespace netcom::LastValueCache

#include "../include/ZapHandler.h"

namespace netcom::ZapHandler {

bool readZapRequest([[maybe_unused]] const std::vector<zmq::message_t> &frames,
                    [[maybe_unused]] std::string &requestId,
                    [[maybe_unused]] AccessPolicy::ZapRequest &zapRequest)
{
    // NETCOM_STUB
    return false;
}

std::vector<zmq::message_t> getZapReplyFrames(
    [[maybe_unused]] const std::string &requestId,
    [[maybe_unused]] const AccessPolicy::ZapStatusType zapStatusType,
    [[maybe_unused]] const std::string &userId)
{
    // NETCOM_STUB
    return std::vector<zmq::message_t>();
}

ZapHandler::ZapHandler(Context::Context &context,
                       const Clock::Clock &clock,
                       const AccessPolicy::AccessPolicy &accessPolicy)
    : GenericWorker::GenericWorker(context, clock, "zap")
    , zapSocket(context, Definitions::SocketType::REP, "zap")
    , accessPolicyMutex()
    , accessPolicy(accessPolicy)
    , allowedCount(0)
    , deniedCount(0)
    , malformedCount(0)
{
    // NETCOM_STUB
}

ZapHandler::~ZapHandler()
{
    // NETCOM_STUB
}

void ZapHandler::reloadAccessPolicy([[maybe_unused]] const AccessPolicy::AccessPolicy &accessPolicy)
{
    // NETCOM_STUB
}

uint64_t ZapHandler::getAllowedCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t ZapHandler::getDeniedCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t ZapHandler::getMalformedCount() const
{
    // NETCOM_STUB
    return 0;
}

bool ZapHandler::openSockets([[maybe_unused]] Reactor::Reactor &reactor)
{
    // NETCOM_STUB
    return false;
}

void ZapHandler::closeSockets()
{
    // NETCOM_STUB
}

void ZapHandler::onReceivedMessage([[maybe_unused]] const size_t socketIndex,
                                   [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void ZapHandler::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

} // namespace netcom::ZapHandler

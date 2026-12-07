#include "../include/Poller.h"

namespace netcom::Poller {

std::string_view fromPollEventType([[maybe_unused]] const PollEventType pollEventType)
{
    // NETCOM_STUB
    return {"UNKNOWN"};
}

PollEventType toPollEventType([[maybe_unused]] const std::string_view pollEventType)
{
    // NETCOM_STUB
    return PollEventType::UNKNOWN;
}

std::string_view fromPollStatusType([[maybe_unused]] const PollStatusType pollStatusType)
{
    // NETCOM_STUB
    return {"UNKNOWN"};
}

PollStatusType toPollStatusType([[maybe_unused]] const std::string_view pollStatusType)
{
    // NETCOM_STUB
    return PollStatusType::UNKNOWN;
}

PollStatusType getPollStatusType([[maybe_unused]] const int errorNumber)
{
    // NETCOM_STUB
    return PollStatusType::UNKNOWN;
}

Poller::Poller()
    : sockets()
    , pollEventTypes()
    , pollItems()
    , pollItemIndexes()
{
    // NETCOM_STUB
}

Poller::~Poller()
{
    // NETCOM_STUB
}

size_t Poller::add([[maybe_unused]] Socket::Socket &socket,
                   [[maybe_unused]] const PollEventType pollEventType)
{
    // NETCOM_STUB
    return 0;
}

void Poller::clear()
{
    // NETCOM_STUB
}

PollStatusType Poller::poll([[maybe_unused]] const std::chrono::milliseconds timeout)
{
    // NETCOM_STUB
    return PollStatusType::UNKNOWN;
}

bool Poller::getReadable([[maybe_unused]] const size_t index) const
{
    // NETCOM_STUB
    return false;
}

bool Poller::getWritable([[maybe_unused]] const size_t index) const
{
    // NETCOM_STUB
    return false;
}

size_t Poller::getSocketCount() const
{
    // NETCOM_STUB
    return 0;
}

} // namespace netcom::Poller

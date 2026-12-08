#include "../include/ServiceQueue.h"

namespace netcom::ServiceQueue {

ServiceQueue::ServiceQueue(const std::string_view service,
                           const size_t maximumQueuedCount,
                           const size_t maximumDeadLetterCount)
    : service(service)
    , maximumQueuedCount(maximumQueuedCount)
    , maximumDeadLetterCount(maximumDeadLetterCount)
    , highLane()
    , normalLane()
    , lowLane()
    , queuedCount(0)
    , deadLetters()
    , droppedDeadLetterCount(0)
{
    // NETCOM_STUB
}

JobqDefinitions::JobqStatusType ServiceQueue::addJob([[maybe_unused]] const QueuedJob &queuedJob)
{
    // NETCOM_STUB
    return JobqDefinitions::JobqStatusType::UNKNOWN;
}

void ServiceQueue::addRequeuedJob([[maybe_unused]] const QueuedJob &queuedJob)
{
    // NETCOM_STUB
}

bool ServiceQueue::takeJob([[maybe_unused]] QueuedJob &queuedJob)
{
    // NETCOM_STUB
    return false;
}

bool ServiceQueue::removeJob([[maybe_unused]] const JobTable::JobKey &jobKey)
{
    // NETCOM_STUB
    return false;
}

std::vector<QueuedJob> ServiceQueue::removeExpiredJobs(
    [[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
    return std::vector<QueuedJob>();
}

void ServiceQueue::addDeadLetter([[maybe_unused]] const JobqMessages::DeadLetter &deadLetter)
{
    // NETCOM_STUB
}

std::vector<JobqMessages::DeadLetter> ServiceQueue::getDeadLetters(
    [[maybe_unused]] const size_t maximumCount) const
{
    // NETCOM_STUB
    return std::vector<JobqMessages::DeadLetter>();
}

std::string ServiceQueue::getService() const
{
    // NETCOM_STUB
    return std::string();
}

size_t ServiceQueue::getQueuedCount() const
{
    // NETCOM_STUB
    return 0;
}

size_t ServiceQueue::getQueuedCount(
    [[maybe_unused]] const JobqDefinitions::PriorityType priorityType) const
{
    // NETCOM_STUB
    return 0;
}

size_t ServiceQueue::getDeadLetterCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t ServiceQueue::getDroppedDeadLetterCount() const
{
    // NETCOM_STUB
    return 0;
}

PriorityLane *ServiceQueue::getPriorityLane(
    [[maybe_unused]] const JobqDefinitions::PriorityType priorityType)
{
    // NETCOM_STUB
    return nullptr;
}

bool ServiceQueue::takeLaneJob([[maybe_unused]] PriorityLane &priorityLane,
                               [[maybe_unused]] QueuedJob &queuedJob)
{
    // NETCOM_STUB
    return false;
}

} // namespace netcom::ServiceQueue

#include "../include/JobTable.h"

namespace netcom::JobTable {

bool isTransitionAllowed([[maybe_unused]] const JobqDefinitions::JobStateType currentJobStateType,
                         [[maybe_unused]] const JobqDefinitions::JobStateType nextJobStateType)
{
    // NETCOM_STUB
    return false;
}

JobTable::JobTable(const size_t maximumRetainedJobCount,
                   const std::chrono::milliseconds retentionPeriod,
                   const uint64_t firstDispatchId)
    : maximumRetainedJobCount(maximumRetainedJobCount)
    , retentionPeriod(retentionPeriod)
    , jobs()
    , finishedJobs()
    , stateCounts()
    , dispatchKeys()
    , nextDispatchId(firstDispatchId)
{
    // NETCOM_STUB
}

bool JobTable::addJob([[maybe_unused]] const Job &job)
{
    // NETCOM_STUB
    return false;
}

bool JobTable::dispatchJob([[maybe_unused]] const JobKey &jobKey,
                           [[maybe_unused]] const std::string &workerName,
                           [[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
    return false;
}

bool JobTable::requeueJob([[maybe_unused]] const JobKey &jobKey)
{
    // NETCOM_STUB
    return false;
}

bool JobTable::finishJob([[maybe_unused]] const JobKey &jobKey,
                         [[maybe_unused]] const std::vector<uint8_t> &resultBytes,
                         [[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
    return false;
}

bool JobTable::failJob([[maybe_unused]] const JobKey &jobKey,
                       [[maybe_unused]] const JobqDefinitions::JobqStatusType jobqStatusType,
                       [[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
    return false;
}

bool JobTable::deadLetterJob([[maybe_unused]] const JobKey &jobKey,
                             [[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
    return false;
}

size_t JobTable::removeRetainedJobs([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
    return 0;
}

bool JobTable::getJob([[maybe_unused]] const JobKey &jobKey, [[maybe_unused]] Job &job) const
{
    // NETCOM_STUB
    return false;
}

JobqDefinitions::JobStateType JobTable::getJobStateType([[maybe_unused]] const JobKey &jobKey) const
{
    // NETCOM_STUB
    return JobqDefinitions::JobStateType::UNKNOWN;
}

bool JobTable::getJobKeyWithDispatchId([[maybe_unused]] const uint64_t dispatchId,
                                       [[maybe_unused]] JobKey &jobKey) const
{
    // NETCOM_STUB
    return false;
}

std::vector<JobKey> JobTable::getWorkerJobs([[maybe_unused]] const std::string &workerName) const
{
    // NETCOM_STUB
    return std::vector<JobKey>();
}

std::vector<JobKey> JobTable::getUnfinishedJobs() const
{
    // NETCOM_STUB
    return std::vector<JobKey>();
}

size_t JobTable::getClientUnfinishedCount([[maybe_unused]] const std::string &clientName) const
{
    // NETCOM_STUB
    return 0;
}

size_t JobTable::getStateCount([[maybe_unused]] const JobqDefinitions::JobStateType jobStateType) const
{
    // NETCOM_STUB
    return 0;
}

size_t JobTable::getJobCount() const
{
    // NETCOM_STUB
    return 0;
}

bool JobTable::changeJobState([[maybe_unused]] Job &job,
                              [[maybe_unused]] const JobqDefinitions::JobStateType jobStateType)
{
    // NETCOM_STUB
    return false;
}

Job *JobTable::getJobWithKey([[maybe_unused]] const JobKey &jobKey)
{
    // NETCOM_STUB
    return nullptr;
}

} // namespace netcom::JobTable

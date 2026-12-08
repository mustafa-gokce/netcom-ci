#include "../include/Dashboard.h"

namespace netcom::Dashboard {

std::string getSparklineText([[maybe_unused]] const std::deque<double> &values,
                             [[maybe_unused]] const size_t length)
{
    // NETCOM_STUB
    return {};
}

Dashboard::Dashboard(const std::string_view prefix, const size_t maximumRowCount)
    : prefix(prefix)
    , maximumRowCount(maximumRowCount)
    , dashboardRows()
    , statusText()
    , deviceCount(0)
    , overflowCount(0)
    , skippedCount(0)
{
    // NETCOM_STUB
}

void Dashboard::onSample([[maybe_unused]] const std::string &topic,
                         [[maybe_unused]] const FleetMessages::SampleValue &sampleValue)
{
    // NETCOM_STUB
}

void Dashboard::onGap([[maybe_unused]] const std::string &topic,
                      [[maybe_unused]] const uint64_t missingCount)
{
    // NETCOM_STUB
}

void Dashboard::onSkipped()
{
    // NETCOM_STUB
}

void Dashboard::setStatusText([[maybe_unused]] const std::string_view statusText)
{
    // NETCOM_STUB
}

void Dashboard::setDeviceCount([[maybe_unused]] const size_t deviceCount)
{
    // NETCOM_STUB
}

std::string Dashboard::getFrameText([[maybe_unused]] const size_t rowCount,
                                    [[maybe_unused]] const size_t columnCount,
                                    [[maybe_unused]] const size_t firstRow,
                                    [[maybe_unused]] const std::chrono::milliseconds wallTime) const
{
    // NETCOM_STUB
    return {};
}

std::vector<DashboardRow> Dashboard::getDashboardRows() const
{
    // NETCOM_STUB
    return {};
}

size_t Dashboard::getRowCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t Dashboard::getOverflowCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t Dashboard::getSkippedCount() const
{
    // NETCOM_STUB
    return 0;
}

} // namespace netcom::Dashboard

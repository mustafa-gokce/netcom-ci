#include "../include/DashboardApplication.h"

#include "../include/FleetSettings.h"

namespace netcom::DashboardApplication {

DashboardApplication::DashboardApplication(Context::Context &context,
                                           const Clock::Clock &clock,
                                           const DashboardConfiguration &dashboardConfiguration)
    : ReactorHandler::ReactorHandler()
    , SubscriberHandler::SubscriberHandler()
    , context(context)
    , clock(clock)
    , dashboardConfiguration(dashboardConfiguration)
    , dashboard(dashboardConfiguration.prefix, FleetSettings::MAXIMUM_DASHBOARD_ROW_COUNT)
    , terminal()
    , registryMirror()
    , subscriber()
    , reactor()
    , retryPolicy(dashboardConfiguration.seed)
    , subscriberIndex(0)
    , firstRow(0)
    , resubscribeAttempt(0)
    , lastHeardTime(std::chrono::milliseconds::zero())
    , nextResubscribeTime(std::chrono::milliseconds::zero())
    , nextDrawTime(std::chrono::milliseconds::zero())
    , quitRequested(false)
{
    // NETCOM_STUB
}

DashboardApplication::~DashboardApplication()
{
    // NETCOM_STUB
}

int DashboardApplication::run()
{
    // NETCOM_STUB
    return 0;
}

void DashboardApplication::onReceivedPublication([[maybe_unused]] const std::string &topic,
                                                 [[maybe_unused]] const Envelope::Envelope &envelope)
{
    // NETCOM_STUB
}

void DashboardApplication::onReceivedGap([[maybe_unused]] const std::string &topic,
                                         [[maybe_unused]] const uint64_t firstMissing,
                                         [[maybe_unused]] const uint64_t lastMissing)
{
    // NETCOM_STUB
}

void DashboardApplication::onReceivedMessage([[maybe_unused]] const size_t socketIndex,
                                             [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void DashboardApplication::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

} // namespace netcom::DashboardApplication

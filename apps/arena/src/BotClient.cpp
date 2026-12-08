#include "../include/BotClient.h"

namespace netcom::BotClient {

bool readBotScript([[maybe_unused]] const std::string_view scriptText,
                   [[maybe_unused]] std::vector<ScriptStep> &scriptSteps)
{
    // NETCOM_STUB
    return false;
}

BotClient::BotClient(Context::Context &context,
                     const Clock::Clock &clock,
                     const std::string_view name,
                     const BotConfiguration &botConfiguration)
    : clock(clock)
    , botConfiguration(botConfiguration)
    , playerClient(context, clock, name, botConfiguration.playerConfiguration)
    , random(botConfiguration.seed)
    , scriptSteps()
    , scriptIndex(0)
    , stepTicksLeft(0)
    , currentInputFlags(0)
    , lastChosenTick(0)
    , chosenInputCount(0)
{
    // NETCOM_STUB
}

BotClient::~BotClient()
{
    // NETCOM_STUB
}

bool BotClient::start()
{
    // NETCOM_STUB
    return false;
}

Poller::PollStatusType BotClient::runOnce([[maybe_unused]] const std::chrono::milliseconds timeout)
{
    // NETCOM_STUB
    return Poller::PollStatusType::UNKNOWN;
}

void BotClient::leave()
{
    // NETCOM_STUB
}

const PlayerClient::PlayerClient &BotClient::getPlayerClient() const
{
    // NETCOM_STUB
    return this->playerClient;
}

ArenaDefinitions::BotBehaviourType BotClient::getBotBehaviourType() const
{
    // NETCOM_STUB
    return ArenaDefinitions::BotBehaviourType::UNKNOWN;
}

uint64_t BotClient::getChosenInputCount() const
{
    // NETCOM_STUB
    return 0;
}

uint8_t BotClient::getInputFlags([[maybe_unused]] const uint64_t tick)
{
    // NETCOM_STUB
    return 0;
}

void BotClient::sendCheatInputs([[maybe_unused]] const uint64_t tick)
{
    // NETCOM_STUB
}

} // namespace netcom::BotClient

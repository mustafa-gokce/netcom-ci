#include "../include/ArenaDefinitions.h"

namespace netcom::ArenaDefinitions {

uint16_t fromArenaMessageType([[maybe_unused]] const ArenaMessageType arenaMessageType)
{
    // NETCOM_STUB
    return 0;
}

ArenaMessageType toArenaMessageType([[maybe_unused]] const uint16_t arenaMessageType)
{
    // NETCOM_STUB
    return ArenaMessageType::UNKNOWN;
}

std::string_view getArenaMessageTypeText([[maybe_unused]] const ArenaMessageType arenaMessageType)
{
    // NETCOM_STUB
    return std::string_view();
}

uint8_t fromEntityKindType([[maybe_unused]] const EntityKindType entityKindType)
{
    // NETCOM_STUB
    return 0;
}

EntityKindType toEntityKindType([[maybe_unused]] const uint8_t entityKindType)
{
    // NETCOM_STUB
    return EntityKindType::UNKNOWN;
}

std::string_view getEntityKindTypeText([[maybe_unused]] const EntityKindType entityKindType)
{
    // NETCOM_STUB
    return std::string_view();
}

uint8_t fromDirectionType([[maybe_unused]] const DirectionType directionType)
{
    // NETCOM_STUB
    return 0;
}

DirectionType toDirectionType([[maybe_unused]] const uint8_t directionType)
{
    // NETCOM_STUB
    return DirectionType::UNKNOWN;
}

std::string_view getDirectionTypeText([[maybe_unused]] const DirectionType directionType)
{
    // NETCOM_STUB
    return std::string_view();
}

uint8_t fromArenaStatusType([[maybe_unused]] const ArenaStatusType arenaStatusType)
{
    // NETCOM_STUB
    return 0;
}

ArenaStatusType toArenaStatusType([[maybe_unused]] const uint8_t arenaStatusType)
{
    // NETCOM_STUB
    return ArenaStatusType::UNKNOWN;
}

std::string_view getArenaStatusTypeText([[maybe_unused]] const ArenaStatusType arenaStatusType)
{
    // NETCOM_STUB
    return std::string_view();
}

uint8_t fromKickReasonType([[maybe_unused]] const KickReasonType kickReasonType)
{
    // NETCOM_STUB
    return 0;
}

KickReasonType toKickReasonType([[maybe_unused]] const uint8_t kickReasonType)
{
    // NETCOM_STUB
    return KickReasonType::UNKNOWN;
}

std::string_view getKickReasonTypeText([[maybe_unused]] const KickReasonType kickReasonType)
{
    // NETCOM_STUB
    return std::string_view();
}

uint8_t fromChannelType([[maybe_unused]] const ChannelType channelType)
{
    // NETCOM_STUB
    return 0;
}

ChannelType toChannelType([[maybe_unused]] const uint8_t channelType)
{
    // NETCOM_STUB
    return ChannelType::UNKNOWN;
}

std::string_view getChannelTypeText([[maybe_unused]] const ChannelType channelType)
{
    // NETCOM_STUB
    return std::string_view();
}

std::string_view fromInputVerdictType([[maybe_unused]] const InputVerdictType inputVerdictType)
{
    // NETCOM_STUB
    return std::string_view();
}

InputVerdictType toInputVerdictType([[maybe_unused]] const std::string_view inputVerdictType)
{
    // NETCOM_STUB
    return InputVerdictType::UNKNOWN;
}

std::string_view fromSessionStateType([[maybe_unused]] const SessionStateType sessionStateType)
{
    // NETCOM_STUB
    return std::string_view();
}

SessionStateType toSessionStateType([[maybe_unused]] const std::string_view sessionStateType)
{
    // NETCOM_STUB
    return SessionStateType::UNKNOWN;
}

std::string_view fromClientStateType([[maybe_unused]] const ClientStateType clientStateType)
{
    // NETCOM_STUB
    return std::string_view();
}

ClientStateType toClientStateType([[maybe_unused]] const std::string_view clientStateType)
{
    // NETCOM_STUB
    return ClientStateType::UNKNOWN;
}

uint16_t fromReplayRecordType([[maybe_unused]] const ReplayRecordType replayRecordType)
{
    // NETCOM_STUB
    return 0;
}

ReplayRecordType toReplayRecordType([[maybe_unused]] const uint16_t replayRecordType)
{
    // NETCOM_STUB
    return ReplayRecordType::UNKNOWN;
}

std::string_view getReplayRecordTypeText([[maybe_unused]] const ReplayRecordType replayRecordType)
{
    // NETCOM_STUB
    return std::string_view();
}

uint8_t fromSimulationCommandType([[maybe_unused]] const SimulationCommandType simulationCommandType)
{
    // NETCOM_STUB
    return 0;
}

SimulationCommandType toSimulationCommandType([[maybe_unused]] const uint8_t simulationCommandType)
{
    // NETCOM_STUB
    return SimulationCommandType::UNKNOWN;
}

uint8_t fromSpectatorCommandType([[maybe_unused]] const SpectatorCommandType spectatorCommandType)
{
    // NETCOM_STUB
    return 0;
}

SpectatorCommandType toSpectatorCommandType([[maybe_unused]] const uint8_t spectatorCommandType)
{
    // NETCOM_STUB
    return SpectatorCommandType::UNKNOWN;
}

std::string_view fromBotBehaviourType([[maybe_unused]] const BotBehaviourType botBehaviourType)
{
    // NETCOM_STUB
    return std::string_view();
}

BotBehaviourType toBotBehaviourType([[maybe_unused]] const std::string_view botBehaviourType)
{
    // NETCOM_STUB
    return BotBehaviourType::UNKNOWN;
}

bool getInArenaRange([[maybe_unused]] const uint16_t messageType)
{
    // NETCOM_STUB
    return false;
}

} // namespace netcom::ArenaDefinitions

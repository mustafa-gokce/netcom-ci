#include "../include/ArenaMessages.h"

namespace netcom::ArenaMessages {

uint16_t getQuantisedPosition([[maybe_unused]] const int32_t position)
{
    // NETCOM_STUB
    return 0;
}

int32_t getPosition([[maybe_unused]] const uint16_t quantisedPosition)
{
    // NETCOM_STUB
    return 0;
}

std::vector<uint8_t> getEntityBlockBytes(
    [[maybe_unused]] const std::vector<EntityState> &entityStates)
{
    // NETCOM_STUB
    return std::vector<uint8_t>();
}

bool readEntityBlock([[maybe_unused]] const uint8_t *data,
                     [[maybe_unused]] const size_t size,
                     [[maybe_unused]] std::vector<EntityState> &entityStates)
{
    // NETCOM_STUB
    return false;
}

std::vector<uint8_t> getEntityChangeBytes(
    [[maybe_unused]] const std::vector<EntityChange> &entityChanges)
{
    // NETCOM_STUB
    return std::vector<uint8_t>();
}

bool readEntityChanges([[maybe_unused]] const uint8_t *data,
                       [[maybe_unused]] const size_t size,
                       [[maybe_unused]] std::vector<EntityChange> &entityChanges)
{
    // NETCOM_STUB
    return false;
}

std::string getRoomTopic([[maybe_unused]] const uint32_t roomId)
{
    // NETCOM_STUB
    return std::string();
}

std::string getSpectatorTopic([[maybe_unused]] const uint32_t roomId)
{
    // NETCOM_STUB
    return std::string();
}

bool readTopicRoomId([[maybe_unused]] const std::string_view topic,
                     [[maybe_unused]] const std::string_view prefix,
                     [[maybe_unused]] uint32_t &roomId)
{
    // NETCOM_STUB
    return false;
}

std::string getTicketAudience([[maybe_unused]] const uint32_t nodeId,
                              [[maybe_unused]] const uint32_t roomId)
{
    // NETCOM_STUB
    return std::string();
}

std::string getNodeSubject([[maybe_unused]] const uint32_t nodeId)
{
    // NETCOM_STUB
    return std::string();
}

bool getNameValid([[maybe_unused]] const std::string_view name)
{
    // NETCOM_STUB
    return false;
}

bool getDatagramSizeAllowed([[maybe_unused]] const size_t groupSize,
                            [[maybe_unused]] const size_t payloadSize)
{
    // NETCOM_STUB
    return false;
}

JoinRequest::JoinRequest(const uint8_t version,
                         const uint32_t roomId,
                         const std::string_view name,
                         const std::vector<uint8_t> &ticket)
    : version(version)
    , roomId(roomId)
    , name(name)
    , ticket(ticket)
{
    // NETCOM_STUB
}

JoinRequest::JoinRequest([[maybe_unused]] const uint8_t *data, [[maybe_unused]] const size_t size)
    : version(0)
    , roomId(0)
    , name()
    , ticket()
{
    // NETCOM_STUB
}

uint8_t JoinRequest::getVersion() const
{
    // NETCOM_STUB
    return 0;
}

uint32_t JoinRequest::getRoomId() const
{
    // NETCOM_STUB
    return 0;
}

std::string JoinRequest::getName() const
{
    // NETCOM_STUB
    return std::string();
}

const std::vector<uint8_t> &JoinRequest::getTicket() const
{
    // NETCOM_STUB
    return this->ticket;
}

JoinResponse::JoinResponse(const JoinResult &joinResult)
    : joinResult(joinResult)
{
    // NETCOM_STUB
}

JoinResponse::JoinResponse([[maybe_unused]] const uint8_t *data, [[maybe_unused]] const size_t size)
    : joinResult()
{
    // NETCOM_STUB
}

const JoinResult &JoinResponse::getJoinResult() const
{
    // NETCOM_STUB
    return this->joinResult;
}

InputMessage::InputMessage(const uint64_t sequence, const uint64_t tick, const uint8_t inputFlags)
    : sequence(sequence)
    , tick(tick)
    , inputFlags(inputFlags)
{
    // NETCOM_STUB
}

InputMessage::InputMessage([[maybe_unused]] const uint8_t *data, [[maybe_unused]] const size_t size)
    : sequence(0)
    , tick(0)
    , inputFlags(0)
{
    // NETCOM_STUB
}

uint64_t InputMessage::getSequence() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t InputMessage::getTick() const
{
    // NETCOM_STUB
    return 0;
}

uint8_t InputMessage::getInputFlags() const
{
    // NETCOM_STUB
    return 0;
}

KeyframeMessage::KeyframeMessage(const uint64_t tick,
                                 const uint64_t acknowledgedSequence,
                                 const std::vector<EntityState> &entityStates)
    : tick(tick)
    , acknowledgedSequence(acknowledgedSequence)
    , entityStates(entityStates)
{
    // NETCOM_STUB
}

KeyframeMessage::KeyframeMessage([[maybe_unused]] const uint8_t *data,
                                 [[maybe_unused]] const size_t size)
    : tick(0)
    , acknowledgedSequence(0)
    , entityStates()
{
    // NETCOM_STUB
}

uint64_t KeyframeMessage::getTick() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t KeyframeMessage::getAcknowledgedSequence() const
{
    // NETCOM_STUB
    return 0;
}

const std::vector<EntityState> &KeyframeMessage::getEntityStates() const
{
    // NETCOM_STUB
    return this->entityStates;
}

DeltaMessage::DeltaMessage(const uint64_t tick,
                           const uint64_t baseTick,
                           const uint64_t acknowledgedSequence,
                           const std::vector<EntityChange> &entityChanges)
    : tick(tick)
    , baseTick(baseTick)
    , acknowledgedSequence(acknowledgedSequence)
    , entityChanges(entityChanges)
{
    // NETCOM_STUB
}

DeltaMessage::DeltaMessage([[maybe_unused]] const uint8_t *data, [[maybe_unused]] const size_t size)
    : tick(0)
    , baseTick(0)
    , acknowledgedSequence(0)
    , entityChanges()
{
    // NETCOM_STUB
}

uint64_t DeltaMessage::getTick() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t DeltaMessage::getBaseTick() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t DeltaMessage::getAcknowledgedSequence() const
{
    // NETCOM_STUB
    return 0;
}

const std::vector<EntityChange> &DeltaMessage::getEntityChanges() const
{
    // NETCOM_STUB
    return this->entityChanges;
}

NackMessage::NackMessage(const ArenaDefinitions::ChannelType channelType, const uint64_t lastTick)
    : channelType(channelType)
    , lastTick(lastTick)
{
    // NETCOM_STUB
}

NackMessage::NackMessage([[maybe_unused]] const uint8_t *data, [[maybe_unused]] const size_t size)
    : channelType()
    , lastTick(0)
{
    // NETCOM_STUB
}

ArenaDefinitions::ChannelType NackMessage::getChannelType() const
{
    // NETCOM_STUB
    return ArenaDefinitions::ChannelType::UNKNOWN;
}

uint64_t NackMessage::getLastTick() const
{
    // NETCOM_STUB
    return 0;
}

KickMessage::KickMessage(const ArenaDefinitions::KickReasonType kickReasonType,
                         const std::string_view text)
    : kickReasonType(kickReasonType)
    , text(text)
{
    // NETCOM_STUB
}

KickMessage::KickMessage([[maybe_unused]] const uint8_t *data, [[maybe_unused]] const size_t size)
    : kickReasonType()
    , text()
{
    // NETCOM_STUB
}

ArenaDefinitions::KickReasonType KickMessage::getKickReasonType() const
{
    // NETCOM_STUB
    return ArenaDefinitions::KickReasonType::UNKNOWN;
}

std::string KickMessage::getText() const
{
    // NETCOM_STUB
    return std::string();
}

LeaveMessage::LeaveMessage()
{
    // NETCOM_STUB
}

LeaveMessage::LeaveMessage([[maybe_unused]] const uint8_t *data, [[maybe_unused]] const size_t size)
{
    // NETCOM_STUB
}

RosterMessage::RosterMessage(const uint64_t tick, const std::vector<RosterEntry> &rosterEntries)
    : tick(tick)
    , rosterEntries(rosterEntries)
{
    // NETCOM_STUB
}

RosterMessage::RosterMessage([[maybe_unused]] const uint8_t *data,
                             [[maybe_unused]] const size_t size)
    : tick(0)
    , rosterEntries()
{
    // NETCOM_STUB
}

uint64_t RosterMessage::getTick() const
{
    // NETCOM_STUB
    return 0;
}

const std::vector<RosterEntry> &RosterMessage::getRosterEntries() const
{
    // NETCOM_STUB
    return this->rosterEntries;
}

MatchRequest::MatchRequest(const uint8_t version,
                           const std::string_view name,
                           const uint32_t previousRoomId)
    : version(version)
    , name(name)
    , previousRoomId(previousRoomId)
{
    // NETCOM_STUB
}

MatchRequest::MatchRequest([[maybe_unused]] const uint8_t *data, [[maybe_unused]] const size_t size)
    : version(0)
    , name()
    , previousRoomId(0)
{
    // NETCOM_STUB
}

uint8_t MatchRequest::getVersion() const
{
    // NETCOM_STUB
    return 0;
}

std::string MatchRequest::getName() const
{
    // NETCOM_STUB
    return std::string();
}

uint32_t MatchRequest::getPreviousRoomId() const
{
    // NETCOM_STUB
    return 0;
}

MatchResponse::MatchResponse(const MatchResult &matchResult)
    : matchResult(matchResult)
{
    // NETCOM_STUB
}

MatchResponse::MatchResponse([[maybe_unused]] const uint8_t *data,
                             [[maybe_unused]] const size_t size)
    : matchResult()
{
    // NETCOM_STUB
}

const MatchResult &MatchResponse::getMatchResult() const
{
    // NETCOM_STUB
    return this->matchResult;
}

NodeReport::NodeReport(const NodeStatus &nodeStatus)
    : nodeStatus(nodeStatus)
{
    // NETCOM_STUB
}

NodeReport::NodeReport([[maybe_unused]] const uint8_t *data, [[maybe_unused]] const size_t size)
    : nodeStatus()
{
    // NETCOM_STUB
}

const NodeStatus &NodeReport::getNodeStatus() const
{
    // NETCOM_STUB
    return this->nodeStatus;
}

} // namespace netcom::ArenaMessages

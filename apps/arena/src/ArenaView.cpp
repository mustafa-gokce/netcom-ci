#include "../include/ArenaView.h"

namespace netcom::ArenaView {

ArenaView::ArenaView()
    : rowCount(0)
    , columnCount(0)
    , playerNames()
{
    // NETCOM_STUB
}

void ArenaView::setSize([[maybe_unused]] const size_t rowCount,
                        [[maybe_unused]] const size_t columnCount)
{
    // NETCOM_STUB
}

void ArenaView::setPlayerName([[maybe_unused]] const uint16_t entityId,
                              [[maybe_unused]] const std::string &name)
{
    // NETCOM_STUB
}

std::vector<std::string> ArenaView::getFrameLines(
    [[maybe_unused]] const World::World &world,
    [[maybe_unused]] const std::vector<ArenaMessages::EntityState> &entityStates,
    [[maybe_unused]] const uint16_t ownEntityId,
    [[maybe_unused]] const Overlay &overlay) const
{
    // NETCOM_STUB
    return std::vector<std::string>();
}

std::string ArenaView::getFrameText(
    [[maybe_unused]] const World::World &world,
    [[maybe_unused]] const std::vector<ArenaMessages::EntityState> &entityStates,
    [[maybe_unused]] const uint16_t ownEntityId,
    [[maybe_unused]] const Overlay &overlay) const
{
    // NETCOM_STUB
    return std::string();
}

} // namespace netcom::ArenaView

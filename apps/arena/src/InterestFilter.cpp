#include "../include/InterestFilter.h"

namespace netcom::InterestFilter {

InterestFilter::InterestFilter(const World::World &world, const int32_t viewRadius)
    : world(world)
    , viewRadius(viewRadius)
{
    // NETCOM_STUB
}

std::vector<ArenaMessages::EntityState> InterestFilter::getPublicStates() const
{
    // NETCOM_STUB
    return std::vector<ArenaMessages::EntityState>();
}

std::vector<ArenaMessages::EntityState> InterestFilter::getVisibleStates(
    [[maybe_unused]] const uint16_t viewerId) const
{
    // NETCOM_STUB
    return std::vector<ArenaMessages::EntityState>();
}

bool InterestFilter::getVisible([[maybe_unused]] const World::Entity &viewer,
                                [[maybe_unused]] const World::Entity &target) const
{
    // NETCOM_STUB
    return false;
}

int32_t InterestFilter::getViewRadius() const
{
    // NETCOM_STUB
    return 0;
}

} // namespace netcom::InterestFilter

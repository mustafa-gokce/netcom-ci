#include <catch2/catch_all.hpp>

#include "../apps/arena/include/RoomServer.h"
#include "../apps/arena/include/SpectatorProxy.h"
#include "../transport/include/Context.h"
#include "../tests/MockClock.h"
#include "../tests/TestSupport.h"

using namespace netcom;
using namespace std::chrono_literals;

class TestSpectators
{
public:
    /*
     * Spectator proxy and spectator feeds test fixture.
     */
    TestSpectators()
    {
        // NETCOM_STUB
    }
    ~TestSpectators() = default;

    // delete copy and move operators
    TestSpectators(const TestSpectators &other) = delete;
    TestSpectators &operator=(const TestSpectators &other) = delete;
    TestSpectators(TestSpectators &&other) noexcept = delete;
    TestSpectators &operator=(TestSpectators &&other) noexcept = delete;
};

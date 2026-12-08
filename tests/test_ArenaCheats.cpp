#include <catch2/catch_all.hpp>

#include "../apps/arena/include/RoomServer.h"
#include "../transport/include/Context.h"
#include "../tests/MockClock.h"
#include "../tests/TestSupport.h"

using namespace netcom;
using namespace std::chrono_literals;

class TestArenaCheats
{
public:
    /*
     * Arena cheats test fixture.
     */
    TestArenaCheats()
    {
        // NETCOM_STUB
    }
    ~TestArenaCheats() = default;

    // delete copy and move operators
    TestArenaCheats(const TestArenaCheats &other) = delete;
    TestArenaCheats &operator=(const TestArenaCheats &other) = delete;
    TestArenaCheats(TestArenaCheats &&other) noexcept = delete;
    TestArenaCheats &operator=(TestArenaCheats &&other) noexcept = delete;
};

#include <catch2/catch_all.hpp>

#include "../apps/arena/include/PlayerClient.h"
#include "../apps/arena/include/RoomServer.h"
#include "../transport/include/Context.h"
#include "../tests/MockClock.h"
#include "../tests/TestSupport.h"

using namespace netcom;
using namespace std::chrono_literals;

class TestPlayerClient
{
public:
    /*
     * Player client test fixture.
     */
    TestPlayerClient()
    {
        // NETCOM_STUB
    }
    ~TestPlayerClient() = default;

    // delete copy and move operators
    TestPlayerClient(const TestPlayerClient &other) = delete;
    TestPlayerClient &operator=(const TestPlayerClient &other) = delete;
    TestPlayerClient(TestPlayerClient &&other) noexcept = delete;
    TestPlayerClient &operator=(TestPlayerClient &&other) noexcept = delete;
};

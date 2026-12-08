#include <catch2/catch_all.hpp>

#include "../apps/arena/include/BotClient.h"
#include "../apps/arena/include/RoomServer.h"
#include "../transport/include/Context.h"
#include "../tests/MockClock.h"
#include "../tests/TestSupport.h"

using namespace netcom;
using namespace std::chrono_literals;

class TestBotClient
{
public:
    /*
     * Bot client test fixture.
     */
    TestBotClient()
    {
        // NETCOM_STUB
    }
    ~TestBotClient() = default;

    // delete copy and move operators
    TestBotClient(const TestBotClient &other) = delete;
    TestBotClient &operator=(const TestBotClient &other) = delete;
    TestBotClient(TestBotClient &&other) noexcept = delete;
    TestBotClient &operator=(TestBotClient &&other) noexcept = delete;
};

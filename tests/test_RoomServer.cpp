#include <catch2/catch_all.hpp>

#include "../apps/arena/include/RoomServer.h"
#include "../transport/include/Context.h"
#include "../tests/MockClock.h"
#include "../tests/TestSupport.h"

using namespace netcom;
using namespace std::chrono_literals;

class TestRoomServer
{
public:
    /*
     * Room server test fixture.
     */
    TestRoomServer()
    {
        // NETCOM_STUB
    }
    ~TestRoomServer() = default;

    // delete copy and move operators
    TestRoomServer(const TestRoomServer &other) = delete;
    TestRoomServer &operator=(const TestRoomServer &other) = delete;
    TestRoomServer(TestRoomServer &&other) noexcept = delete;
    TestRoomServer &operator=(TestRoomServer &&other) noexcept = delete;
};

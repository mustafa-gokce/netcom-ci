#include <catch2/catch_all.hpp>

#include "../apps/arena/include/Lobby.h"
#include "../apps/arena/include/RoomServer.h"
#include "../transport/include/Context.h"
#include "../tests/MockClock.h"
#include "../tests/TestSupport.h"

using namespace netcom;
using namespace std::chrono_literals;

class TestLobby
{
public:
    /*
     * Lobby test fixture.
     */
    TestLobby()
    {
        // NETCOM_STUB
    }
    ~TestLobby() = default;

    // delete copy and move operators
    TestLobby(const TestLobby &other) = delete;
    TestLobby &operator=(const TestLobby &other) = delete;
    TestLobby(TestLobby &&other) noexcept = delete;
    TestLobby &operator=(TestLobby &&other) noexcept = delete;
};

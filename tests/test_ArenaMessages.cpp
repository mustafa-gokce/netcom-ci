#include <catch2/catch_all.hpp>

#include "../apps/arena/include/ArenaMessages.h"
#include "../message/include/Envelope.h"

using namespace netcom;
using namespace std::chrono_literals;

class TestArenaMessages
{
public:
    /*
     * Arena messages test fixture.
     */
    TestArenaMessages()
    {
        // NETCOM_STUB
    }
    ~TestArenaMessages() = default;

    // delete copy and move operators
    TestArenaMessages(const TestArenaMessages &other) = delete;
    TestArenaMessages &operator=(const TestArenaMessages &other) = delete;
    TestArenaMessages(TestArenaMessages &&other) noexcept = delete;
    TestArenaMessages &operator=(TestArenaMessages &&other) noexcept = delete;
};

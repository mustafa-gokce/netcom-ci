#include <catch2/catch_all.hpp>

#include "../apps/arena/include/ArenaDefinitions.h"
#include "../apps/arena/include/ArenaSettings.h"

using namespace netcom;
using namespace std::chrono_literals;

class TestArenaDefinitions
{
public:
    /*
     * Arena definitions test fixture.
     */
    TestArenaDefinitions()
    {
        // NETCOM_STUB
    }
    ~TestArenaDefinitions() = default;

    // delete copy and move operators
    TestArenaDefinitions(const TestArenaDefinitions &other) = delete;
    TestArenaDefinitions &operator=(const TestArenaDefinitions &other) = delete;
    TestArenaDefinitions(TestArenaDefinitions &&other) noexcept = delete;
    TestArenaDefinitions &operator=(TestArenaDefinitions &&other) noexcept = delete;
};

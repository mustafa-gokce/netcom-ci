#include <catch2/catch_all.hpp>

#include "../apps/arena/include/World.h"

using namespace netcom;
using namespace std::chrono_literals;

class TestWorld
{
public:
    /*
     * World test fixture.
     */
    TestWorld()
    {
        // NETCOM_STUB
    }
    ~TestWorld() = default;

    // delete copy and move operators
    TestWorld(const TestWorld &other) = delete;
    TestWorld &operator=(const TestWorld &other) = delete;
    TestWorld(TestWorld &&other) noexcept = delete;
    TestWorld &operator=(TestWorld &&other) noexcept = delete;
};

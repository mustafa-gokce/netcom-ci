#include <catch2/catch_all.hpp>

#include "../apps/arena/include/Room.h"

using namespace netcom;
using namespace std::chrono_literals;

class TestRoom
{
public:
    /*
     * Room test fixture.
     */
    TestRoom()
    {
        // NETCOM_STUB
    }
    ~TestRoom() = default;

    // delete copy and move operators
    TestRoom(const TestRoom &other) = delete;
    TestRoom &operator=(const TestRoom &other) = delete;
    TestRoom(TestRoom &&other) noexcept = delete;
    TestRoom &operator=(TestRoom &&other) noexcept = delete;
};

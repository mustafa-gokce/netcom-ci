#include <catch2/catch_all.hpp>

#include "../apps/arena/include/ArenaView.h"

using namespace netcom;
using namespace std::chrono_literals;

class TestArenaView
{
public:
    /*
     * Arena view test fixture.
     */
    TestArenaView()
    {
        // NETCOM_STUB
    }
    ~TestArenaView() = default;

    // delete copy and move operators
    TestArenaView(const TestArenaView &other) = delete;
    TestArenaView &operator=(const TestArenaView &other) = delete;
    TestArenaView(TestArenaView &&other) noexcept = delete;
    TestArenaView &operator=(TestArenaView &&other) noexcept = delete;
};

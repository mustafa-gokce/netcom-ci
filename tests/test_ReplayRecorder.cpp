#include <catch2/catch_all.hpp>

#include "../apps/arena/include/ReplayPlayer.h"
#include "../apps/arena/include/ReplayRecorder.h"

using namespace netcom;
using namespace std::chrono_literals;

class TestReplayRecorder
{
public:
    /*
     * Replay recorder and replay player test fixture.
     */
    TestReplayRecorder()
    {
        // NETCOM_STUB
    }
    ~TestReplayRecorder() = default;

    // delete copy and move operators
    TestReplayRecorder(const TestReplayRecorder &other) = delete;
    TestReplayRecorder &operator=(const TestReplayRecorder &other) = delete;
    TestReplayRecorder(TestReplayRecorder &&other) noexcept = delete;
    TestReplayRecorder &operator=(TestReplayRecorder &&other) noexcept = delete;
};

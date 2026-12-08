#include <catch2/catch_all.hpp>

#include "../apps/arena/include/SnapshotBuilder.h"

using namespace netcom;
using namespace std::chrono_literals;

class TestSnapshotBuilder
{
public:
    /*
     * Snapshot builder test fixture.
     */
    TestSnapshotBuilder()
    {
        // NETCOM_STUB
    }
    ~TestSnapshotBuilder() = default;

    // delete copy and move operators
    TestSnapshotBuilder(const TestSnapshotBuilder &other) = delete;
    TestSnapshotBuilder &operator=(const TestSnapshotBuilder &other) = delete;
    TestSnapshotBuilder(TestSnapshotBuilder &&other) noexcept = delete;
    TestSnapshotBuilder &operator=(TestSnapshotBuilder &&other) noexcept = delete;
};

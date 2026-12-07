#include <catch2/catch_all.hpp>

#include "../patterns/include/SequenceTracker.h"

using namespace netcom;

class TestSequenceTracker
{
public:
    /*
     * Sequence tracker test fixture.
     */
    TestSequenceTracker()
    {
        // NETCOM_STUB
    }
    ~TestSequenceTracker() = default;

    // delete copy and move operators
    TestSequenceTracker(const TestSequenceTracker &other) = delete;
    TestSequenceTracker &operator=(const TestSequenceTracker &other) = delete;
    TestSequenceTracker(TestSequenceTracker &&other) noexcept = delete;
    TestSequenceTracker &operator=(TestSequenceTracker &&other) noexcept = delete;
};

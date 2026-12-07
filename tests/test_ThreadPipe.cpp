#include <catch2/catch_all.hpp>

#include "../transport/include/ThreadPipe.h"

using namespace netcom;

class TestThreadPipe
{
public:
    /*
     * Thread pipe test fixture.
     */
    TestThreadPipe()
    {
        // NETCOM_STUB
    }
    ~TestThreadPipe() = default;

    // delete copy and move operators
    TestThreadPipe(const TestThreadPipe &other) = delete;
    TestThreadPipe &operator=(const TestThreadPipe &other) = delete;
    TestThreadPipe(TestThreadPipe &&other) noexcept = delete;
    TestThreadPipe &operator=(TestThreadPipe &&other) noexcept = delete;
};

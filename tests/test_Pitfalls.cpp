#include <zmq.hpp>

#include <catch2/catch_all.hpp>

#include "../transport/include/Socket.h"

using namespace netcom;

class TestPitfalls
{
public:
    /*
     * Pitfalls test fixture.
     */
    TestPitfalls()
    {
        // NETCOM_STUB
    }
    ~TestPitfalls() = default;

    // delete copy and move operators
    TestPitfalls(const TestPitfalls &other) = delete;
    TestPitfalls &operator=(const TestPitfalls &other) = delete;
    TestPitfalls(TestPitfalls &&other) noexcept = delete;
    TestPitfalls &operator=(TestPitfalls &&other) noexcept = delete;
};

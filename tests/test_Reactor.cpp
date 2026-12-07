#include <catch2/catch_all.hpp>

#include "../transport/include/Reactor.h"

using namespace netcom;

class TestReactor
{
public:
    /*
     * Reactor test fixture.
     */
    TestReactor()
    {
        // NETCOM_STUB
    }
    ~TestReactor() = default;

    // delete copy and move operators
    TestReactor(const TestReactor &other) = delete;
    TestReactor &operator=(const TestReactor &other) = delete;
    TestReactor(TestReactor &&other) noexcept = delete;
    TestReactor &operator=(TestReactor &&other) noexcept = delete;
};

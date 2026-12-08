#include <catch2/catch_all.hpp>

#include <zmq.hpp>

#include "../apps/arena/include/ArenaMessages.h"
#include "../tests/TestSupport.h"

using namespace netcom;
using namespace std::chrono_literals;

class TestDraftApi
{
public:
    /*
     * Draft API test fixture.
     */
    TestDraftApi()
    {
        // NETCOM_STUB
    }
    ~TestDraftApi() = default;

    // delete copy and move operators
    TestDraftApi(const TestDraftApi &other) = delete;
    TestDraftApi &operator=(const TestDraftApi &other) = delete;
    TestDraftApi(TestDraftApi &&other) noexcept = delete;
    TestDraftApi &operator=(TestDraftApi &&other) noexcept = delete;
};

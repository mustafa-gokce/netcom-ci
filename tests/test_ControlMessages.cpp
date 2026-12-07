#include <catch2/catch_all.hpp>

#include "../message/include/ControlMessages.h"

using namespace netcom;

class TestControlMessages
{
public:
    /*
     * Control messages test fixture.
     */
    TestControlMessages()
    {
        // NETCOM_STUB
    }
    ~TestControlMessages() = default;

    // delete copy and move operators
    TestControlMessages(const TestControlMessages &other) = delete;
    TestControlMessages &operator=(const TestControlMessages &other) = delete;
    TestControlMessages(TestControlMessages &&other) noexcept = delete;
    TestControlMessages &operator=(TestControlMessages &&other) noexcept = delete;
};

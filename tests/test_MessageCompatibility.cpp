#include <catch2/catch_all.hpp>

#include "../message/include/Envelope.h"

using namespace netcom;

class TestMessageCompatibility
{
public:
    /*
     * Message compatibility test fixture.
     */
    TestMessageCompatibility()
    {
        // NETCOM_STUB
    }
    ~TestMessageCompatibility() = default;

    // delete copy and move operators
    TestMessageCompatibility(const TestMessageCompatibility &other) = delete;
    TestMessageCompatibility &operator=(const TestMessageCompatibility &other) = delete;
    TestMessageCompatibility(TestMessageCompatibility &&other) noexcept = delete;
    TestMessageCompatibility &operator=(TestMessageCompatibility &&other) noexcept = delete;
};

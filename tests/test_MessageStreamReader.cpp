#include <catch2/catch_all.hpp>

#include "../message/include/MessageStreamReader.h"

using namespace netcom;

class TestMessageStreamReader
{
public:
    /*
     * Message stream reader test fixture.
     */
    TestMessageStreamReader()
    {
        // NETCOM_STUB
    }
    ~TestMessageStreamReader() = default;

    // delete copy and move operators
    TestMessageStreamReader(const TestMessageStreamReader &other) = delete;
    TestMessageStreamReader &operator=(const TestMessageStreamReader &other) = delete;
    TestMessageStreamReader(TestMessageStreamReader &&other) noexcept = delete;
    TestMessageStreamReader &operator=(TestMessageStreamReader &&other) noexcept = delete;
};

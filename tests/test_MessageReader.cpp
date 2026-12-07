#include <catch2/catch_all.hpp>

#include "../message/include/MessageReader.h"

using namespace netcom;

class TestMessageReader
{
public:
    /*
     * Message reader test fixture.
     */
    TestMessageReader()
    {
        // NETCOM_STUB
    }
    ~TestMessageReader() = default;

    // delete copy and move operators
    TestMessageReader(const TestMessageReader &other) = delete;
    TestMessageReader &operator=(const TestMessageReader &other) = delete;
    TestMessageReader(TestMessageReader &&other) noexcept = delete;
    TestMessageReader &operator=(TestMessageReader &&other) noexcept = delete;
};

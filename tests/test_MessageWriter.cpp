#include <catch2/catch_all.hpp>

#include "../message/include/MessageWriter.h"

using namespace netcom;

class TestMessageWriter
{
public:
    /*
     * Message writer test fixture.
     */
    TestMessageWriter()
    {
        // NETCOM_STUB
    }
    ~TestMessageWriter() = default;

    // delete copy and move operators
    TestMessageWriter(const TestMessageWriter &other) = delete;
    TestMessageWriter &operator=(const TestMessageWriter &other) = delete;
    TestMessageWriter(TestMessageWriter &&other) noexcept = delete;
    TestMessageWriter &operator=(TestMessageWriter &&other) noexcept = delete;
};

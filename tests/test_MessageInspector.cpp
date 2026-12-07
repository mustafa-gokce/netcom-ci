#include <catch2/catch_all.hpp>

#include "../message/include/MessageInspector.h"

using namespace netcom;

class TestMessageInspector
{
public:
    /*
     * Message inspector test fixture.
     */
    TestMessageInspector()
    {
        // NETCOM_STUB
    }
    ~TestMessageInspector() = default;

    // delete copy and move operators
    TestMessageInspector(const TestMessageInspector &other) = delete;
    TestMessageInspector &operator=(const TestMessageInspector &other) = delete;
    TestMessageInspector(TestMessageInspector &&other) noexcept = delete;
    TestMessageInspector &operator=(TestMessageInspector &&other) noexcept = delete;
};

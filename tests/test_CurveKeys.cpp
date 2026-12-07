#include <catch2/catch_all.hpp>

#include "../security/include/CurveKeys.h"

using namespace netcom;

class TestCurveKeys
{
public:
    /*
     * CURVE keys test fixture.
     */
    TestCurveKeys()
    {
        // NETCOM_STUB
    }
    ~TestCurveKeys() = default;

    // delete copy and move operators
    TestCurveKeys(const TestCurveKeys &other) = delete;
    TestCurveKeys &operator=(const TestCurveKeys &other) = delete;
    TestCurveKeys(TestCurveKeys &&other) noexcept = delete;
    TestCurveKeys &operator=(TestCurveKeys &&other) noexcept = delete;
};

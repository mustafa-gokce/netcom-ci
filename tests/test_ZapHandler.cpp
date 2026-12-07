#include <catch2/catch_all.hpp>

#include "../security/include/ZapHandler.h"

using namespace netcom;

class TestZapHandler
{
public:
    /*
     * ZAP handler test fixture.
     */
    TestZapHandler()
    {
        // NETCOM_STUB
    }
    ~TestZapHandler() = default;

    // delete copy and move operators
    TestZapHandler(const TestZapHandler &other) = delete;
    TestZapHandler &operator=(const TestZapHandler &other) = delete;
    TestZapHandler(TestZapHandler &&other) noexcept = delete;
    TestZapHandler &operator=(TestZapHandler &&other) noexcept = delete;
};

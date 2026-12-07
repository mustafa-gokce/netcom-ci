#include <catch2/catch_all.hpp>

#include "../message/include/Envelope.h"

using namespace netcom;

class TestEnvelope
{
public:
    /*
     * Envelope test fixture.
     */
    TestEnvelope()
    {
        // NETCOM_STUB
    }
    ~TestEnvelope() = default;

    // delete copy and move operators
    TestEnvelope(const TestEnvelope &other) = delete;
    TestEnvelope &operator=(const TestEnvelope &other) = delete;
    TestEnvelope(TestEnvelope &&other) noexcept = delete;
    TestEnvelope &operator=(TestEnvelope &&other) noexcept = delete;
};

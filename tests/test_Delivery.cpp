#include <catch2/catch_all.hpp>

#include "../transport/include/Socket.h"

using namespace netcom;

class TestDelivery
{
public:
    /*
     * Delivery test fixture.
     */
    TestDelivery()
    {
        // NETCOM_STUB
    }
    ~TestDelivery() = default;

    // delete copy and move operators
    TestDelivery(const TestDelivery &other) = delete;
    TestDelivery &operator=(const TestDelivery &other) = delete;
    TestDelivery(TestDelivery &&other) noexcept = delete;
    TestDelivery &operator=(TestDelivery &&other) noexcept = delete;
};

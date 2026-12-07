#include <catch2/catch_all.hpp>

#include "../patterns/include/Publisher.h"
#include "../patterns/include/Subscriber.h"

using namespace netcom;

class TestPublishSubscribe
{
public:
    /*
     * Publish-subscribe test fixture.
     */
    TestPublishSubscribe()
    {
        // NETCOM_STUB
    }
    ~TestPublishSubscribe() = default;

    // delete copy and move operators
    TestPublishSubscribe(const TestPublishSubscribe &other) = delete;
    TestPublishSubscribe &operator=(const TestPublishSubscribe &other) = delete;
    TestPublishSubscribe(TestPublishSubscribe &&other) noexcept = delete;
    TestPublishSubscribe &operator=(TestPublishSubscribe &&other) noexcept = delete;
};

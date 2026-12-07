#include <catch2/catch_all.hpp>

#include "../transport/include/GenericWorker.h"

using namespace netcom;

class TestGenericWorker
{
public:
    /*
     * Generic worker test fixture.
     */
    TestGenericWorker()
    {
        // NETCOM_STUB
    }
    ~TestGenericWorker() = default;

    // delete copy and move operators
    TestGenericWorker(const TestGenericWorker &other) = delete;
    TestGenericWorker &operator=(const TestGenericWorker &other) = delete;
    TestGenericWorker(TestGenericWorker &&other) noexcept = delete;
    TestGenericWorker &operator=(TestGenericWorker &&other) noexcept = delete;
};

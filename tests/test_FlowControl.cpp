#include <catch2/catch_all.hpp>

#include "../transport/include/Socket.h"
#include "../transport/include/SocketOptions.h"

using namespace netcom;

class TestFlowControl
{
public:
    /*
     * Flow control test fixture.
     */
    TestFlowControl()
    {
        // NETCOM_STUB
    }
    ~TestFlowControl() = default;

    // delete copy and move operators
    TestFlowControl(const TestFlowControl &other) = delete;
    TestFlowControl &operator=(const TestFlowControl &other) = delete;
    TestFlowControl(TestFlowControl &&other) noexcept = delete;
    TestFlowControl &operator=(TestFlowControl &&other) noexcept = delete;
};

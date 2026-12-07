#include <msgpack.hpp>

#include <catch2/catch_all.hpp>

class TestApiMessagePackStream
{
public:
    /*
     * MessagePack stream API test fixture.
     */
    TestApiMessagePackStream()
    {
        // NETCOM_STUB
    }
    ~TestApiMessagePackStream() = default;

    // delete copy and move operators
    TestApiMessagePackStream(const TestApiMessagePackStream &other) = delete;
    TestApiMessagePackStream &operator=(const TestApiMessagePackStream &other) = delete;
    TestApiMessagePackStream(TestApiMessagePackStream &&other) noexcept = delete;
    TestApiMessagePackStream &operator=(TestApiMessagePackStream &&other) noexcept = delete;
};

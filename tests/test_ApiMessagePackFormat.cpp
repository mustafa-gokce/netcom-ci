#include <msgpack.hpp>

#include <catch2/catch_all.hpp>

class TestApiMessagePackFormat
{
public:
    /*
     * MessagePack format API test fixture.
     */
    TestApiMessagePackFormat()
    {
        // NETCOM_STUB
    }
    ~TestApiMessagePackFormat() = default;

    // delete copy and move operators
    TestApiMessagePackFormat(const TestApiMessagePackFormat &other) = delete;
    TestApiMessagePackFormat &operator=(const TestApiMessagePackFormat &other) = delete;
    TestApiMessagePackFormat(TestApiMessagePackFormat &&other) noexcept = delete;
    TestApiMessagePackFormat &operator=(TestApiMessagePackFormat &&other) noexcept = delete;
};

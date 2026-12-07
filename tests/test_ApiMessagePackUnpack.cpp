#include <msgpack.hpp>

#include <catch2/catch_all.hpp>

class TestApiMessagePackUnpack
{
public:
    /*
     * MessagePack unpack API test fixture.
     */
    TestApiMessagePackUnpack()
    {
        // NETCOM_STUB
    }
    ~TestApiMessagePackUnpack() = default;

    // delete copy and move operators
    TestApiMessagePackUnpack(const TestApiMessagePackUnpack &other) = delete;
    TestApiMessagePackUnpack &operator=(const TestApiMessagePackUnpack &other) = delete;
    TestApiMessagePackUnpack(TestApiMessagePackUnpack &&other) noexcept = delete;
    TestApiMessagePackUnpack &operator=(TestApiMessagePackUnpack &&other) noexcept = delete;
};

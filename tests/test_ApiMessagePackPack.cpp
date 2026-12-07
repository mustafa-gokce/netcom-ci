#include <msgpack.hpp>

#include <catch2/catch_all.hpp>

class TestApiMessagePackPack
{
public:
    /*
     * MessagePack pack API test fixture.
     */
    TestApiMessagePackPack()
    {
        // NETCOM_STUB
    }
    ~TestApiMessagePackPack() = default;

    // delete copy and move operators
    TestApiMessagePackPack(const TestApiMessagePackPack &other) = delete;
    TestApiMessagePackPack &operator=(const TestApiMessagePackPack &other) = delete;
    TestApiMessagePackPack(TestApiMessagePackPack &&other) noexcept = delete;
    TestApiMessagePackPack &operator=(TestApiMessagePackPack &&other) noexcept = delete;
};

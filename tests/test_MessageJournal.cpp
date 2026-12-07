#include <catch2/catch_all.hpp>

#include "../message/include/MessageJournal.h"

using namespace netcom;

class TestMessageJournal
{
public:
    /*
     * Message journal test fixture.
     */
    TestMessageJournal()
    {
        // NETCOM_STUB
    }
    ~TestMessageJournal() = default;

    // delete copy and move operators
    TestMessageJournal(const TestMessageJournal &other) = delete;
    TestMessageJournal &operator=(const TestMessageJournal &other) = delete;
    TestMessageJournal(TestMessageJournal &&other) noexcept = delete;
    TestMessageJournal &operator=(TestMessageJournal &&other) noexcept = delete;
};

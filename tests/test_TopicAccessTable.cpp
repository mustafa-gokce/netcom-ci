#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/fleet/include/TopicAccessTable.h"

using namespace std::chrono_literals;
using namespace netcom;

class TestTopicAccessTable
{
public:
    /*
     * Topic access table test fixture.
     */
    TestTopicAccessTable()
        : topicAccessTable()
    {}
    ~TestTopicAccessTable() = default;

    // delete copy and move operators
    TestTopicAccessTable(const TestTopicAccessTable &other) = delete;
    TestTopicAccessTable &operator=(const TestTopicAccessTable &other) = delete;
    TestTopicAccessTable(TestTopicAccessTable &&other) noexcept = delete;
    TestTopicAccessTable &operator=(TestTopicAccessTable &&other) noexcept = delete;

protected:
    TopicAccessTable::TopicAccessTable topicAccessTable; // table under test
};

TEST_CASE_METHOD(TestTopicAccessTable,
                 "A device publishes its own prefix and nothing else",
                 "[TopicAccessTable][.][testPublish]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestTopicAccessTable,
                 "A consumer subscribes inside its prefixes only",
                 "[TopicAccessTable][.][testSubscribe]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestTopicAccessTable,
                 "A user id without an entry and a removed user may do nothing",
                 "[TopicAccessTable][.][testUnknownAndRemoved]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

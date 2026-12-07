#ifndef NETCOM_MESSAGE_INSPECTOR_H
#define NETCOM_MESSAGE_INSPECTOR_H

#include <cstddef>
#include <cstdint>
#include <string>

#include <msgpack.hpp>

#include "../../core/include/Definitions.h"
#include "../../core/include/Settings.h"

namespace netcom::MessageInspector {

/*
 * Limits of a decoded message, the defaults are the build values of Settings.
 */
struct MessageLimits
{
    size_t maximumMessageSize = Settings::MaximumMessageSize;     // largest message in bytes
    size_t maximumArraySize = Settings::MaximumArraySize;         // most elements of one array
    size_t maximumMapSize = Settings::MaximumMapSize;             // most pairs of one map
    size_t maximumStringSize = Settings::MaximumStringSize;       // largest string in bytes
    size_t maximumBinarySize = Settings::MaximumBinarySize;       // largest binary in bytes
    size_t maximumExtensionSize = Settings::MaximumExtensionSize; // largest extension in bytes
    size_t maximumNestingDepth = Settings::MaximumNestingDepth;   // deepest nesting of containers
};

/*
 * Get the type of the first object of the bytes from its first byte, without decoding it.
 * Get false for no bytes and for the never used byte 0xC1.
 */
[[nodiscard]] bool peekType(const uint8_t *data,
                            size_t size,
                            msgpack::type::object_type &objectType);

/*
 * Get the first object of the bytes as text, one line per node with its depth as indentation.
 * The bytes are inspected first with the limits of Settings, the text holds only the nodes of a decoded message.
 */
[[nodiscard]] Definitions::MessageStatusType getMessageText(const uint8_t *data,
                                                            size_t size,
                                                            std::string &text);

class MessageInspector final : public msgpack::null_visitor
{
public:
    /*
     * Validator of untrusted bytes that walks them with msgpack::parse before any object is allocated.
     * It refuses a message deeper than the nesting limit and a container above its count limit.
     * It refuses a string, binary or extension above its size limit.
     * It refuses containers that declare more nodes than the message has bytes.
     */
    MessageInspector();
    explicit MessageInspector(const MessageLimits &messageLimits);
    ~MessageInspector();

    // delete copy constructor and copy assignment operator
    MessageInspector(const MessageInspector &) = delete;
    MessageInspector &operator=(const MessageInspector &) = delete;

    // delete move constructor and move assignment operator
    MessageInspector(MessageInspector &&) = delete;
    MessageInspector &operator=(MessageInspector &&) = delete;

public:
    /*
     * Inspect the first object of the bytes and get DECODED or the reason of the refusal.
     * The reasons are TOO_LARGE, TRUNCATED, MALFORMED_PAYLOAD, LIMIT_EXCEEDED and TRAILING_BYTES.
     */
    [[nodiscard]] Definitions::MessageStatusType inspect(const uint8_t *data, size_t size);

public:
    /*
     * Get the number of nodes of the last inspected message.
     */
    [[nodiscard]] size_t getNodeCount() const;

    /*
     * Get the deepest nesting of the last inspected message.
     */
    [[nodiscard]] size_t getNestingDepth() const;

    /*
     * Get the number of bytes that the last inspection parsed.
     */
    [[nodiscard]] size_t getParsedSize() const;

public:
    /*
     * Count a nil node, a callback of msgpack::parse.
     */
    [[nodiscard]] bool visit_nil();

    /*
     * Count a boolean node.
     */
    [[nodiscard]] bool visit_boolean(bool value);

    /*
     * Count a positive integer node.
     */
    [[nodiscard]] bool visit_positive_integer(uint64_t value);

    /*
     * Count a negative integer node.
     */
    [[nodiscard]] bool visit_negative_integer(int64_t value);

    /*
     * Count a 32-bit float node.
     */
    [[nodiscard]] bool visit_float32(float value);

    /*
     * Count a 64-bit float node.
     */
    [[nodiscard]] bool visit_float64(double value);

    /*
     * Count a string node and check its size.
     */
    [[nodiscard]] bool visit_str(const char *value, uint32_t size);

    /*
     * Count a binary node and check its size.
     */
    [[nodiscard]] bool visit_bin(const char *value, uint32_t size);

    /*
     * Count an extension node and check its size.
     */
    [[nodiscard]] bool visit_ext(const char *value, size_t size);

    /*
     * Count an array node, check its element count and the nesting depth.
     */
    [[nodiscard]] bool start_array(uint32_t size);

    /*
     * Leave an array.
     */
    [[nodiscard]] bool end_array();

    /*
     * Count a map node, check its pair count and the nesting depth.
     */
    [[nodiscard]] bool start_map(uint32_t size);

    /*
     * Leave a map.
     */
    [[nodiscard]] bool end_map();

    /*
     * Note a malformed byte.
     */
    void parse_error(size_t parsedOffset, size_t errorOffset);

    /*
     * Note bytes that end inside an object.
     */
    void insufficient_bytes(size_t parsedOffset, size_t errorOffset);

private:
    /*
     * Count a node and the nodes that a container declares, refuse more than the message has bytes.
     */
    [[nodiscard]] bool addNodes(size_t nodeCount);

private:
    const MessageLimits messageLimits;                // limits of a message
    Definitions::MessageStatusType messageStatusType; // result of the running inspection
    size_t messageSize;                               // size of the inspected bytes
    size_t nodeCount;                                 // counted and declared nodes
    size_t depth;                                     // current nesting of arrays and maps
    size_t nestingDepth;                              // deepest nesting
    size_t parsedSize;                                // parsed bytes of the last inspection
};

} // namespace netcom::MessageInspector

#endif // NETCOM_MESSAGE_INSPECTOR_H

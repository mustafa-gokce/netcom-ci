#include <cstddef>
#include <cstdint>

#include "../message/include/MessageStreamReader.h"

/*
 * Fuzz entry point of the message stream reader.
 */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size);

extern "C" int LLVMFuzzerTestOneInput([[maybe_unused]] const uint8_t *data,
                                      [[maybe_unused]] const size_t size)
{
    // NETCOM_STUB
    return 0;
}

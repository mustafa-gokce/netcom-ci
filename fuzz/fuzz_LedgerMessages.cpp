#include <cstddef>
#include <cstdint>

#include "../apps/ledger/include/LedgerDefinitions.h"
#include "../apps/ledger/include/LedgerMessages.h"

/*
 * Fuzz entry point of the ledger messages, the first two bytes select the message type and the rest is the body.
 */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size);

extern "C" int LLVMFuzzerTestOneInput([[maybe_unused]] const uint8_t *data,
                                      [[maybe_unused]] const size_t size)
{
    // NETCOM_STUB
    return 0;
}

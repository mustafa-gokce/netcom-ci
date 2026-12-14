#include "../include/SocketOptions.h"

#include <zmq.h>

#include "../../core/include/Utils.h"

namespace netcom::SocketOptions {

namespace {

/*
 * Warn about a draft option that libzmq refused, with the field and the error text.
 */
void warnAboutDraftOption(const std::string &socketName, const std::string &fieldName)
{
    // warn the user
    const int errorNumber = zmq_errno();
    const std::string warningMessage = "Socket " + socketName + " can not apply " + fieldName + ": "
                                       + zmq_strerror(errorNumber);
    Utils::logWarning(warningMessage);
}

} // namespace

Definitions::SocketStatusType applyDraftOptions(void *socketHandle,
                                                const std::string &socketName,
                                                const SocketOptions &socketOptions)
{
    // multicast loop only when it is off, the C API reports a refusal as a result
    if (socketOptions.multicastLoop != Settings::MULTICAST_LOOP) {
        const int multicastLoopValue = socketOptions.multicastLoop ? 1 : 0;
        if (zmq_setsockopt(socketHandle,
                           ZMQ_MULTICAST_LOOP,
                           &multicastLoopValue,
                           sizeof(multicastLoopValue))
            != 0) {
            // warn the user
            warnAboutDraftOption(socketName, "multicastLoop");

            // do not proceed further
            return Definitions::SocketStatusType::OPTION_FAILED;
        }
    }

    // draft options applied successfully
    return Definitions::SocketStatusType::OPENED;
}

} // namespace netcom::SocketOptions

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

    // priority only when given, a value above 6 would abort the process in the I/O thread without CAP_NET_ADMIN
    if (socketOptions.priority != Settings::SOCKET_PRIORITY) {
        if (socketOptions.priority > Settings::MAXIMUM_UNPRIVILEGED_PRIORITY) {
            // warn the user
            const std::string warningMessage
                = "Socket " + socketName + " can not apply priority "
                  + std::to_string(socketOptions.priority)
                  + ", above 6 it needs CAP_NET_ADMIN and libzmq aborts the process without it";
            Utils::logWarning(warningMessage);

            // do not proceed further
            return Definitions::SocketStatusType::OPTION_FAILED;
        }
        if (zmq_setsockopt(socketHandle,
                           ZMQ_PRIORITY,
                           &socketOptions.priority,
                           sizeof(socketOptions.priority))
            != 0) {
            // warn the user
            warnAboutDraftOption(socketName, "priority");

            // do not proceed further
            return Definitions::SocketStatusType::OPTION_FAILED;
        }
    }

    // the login of the SOCKS5 proxy only when given
    if (!socketOptions.socksUserName.empty()
        && (zmq_setsockopt(socketHandle,
                           ZMQ_SOCKS_USERNAME,
                           socketOptions.socksUserName.data(),
                           socketOptions.socksUserName.size())
                != 0
            || zmq_setsockopt(socketHandle,
                              ZMQ_SOCKS_PASSWORD,
                              socketOptions.socksPassword.data(),
                              socketOptions.socksPassword.size())
                   != 0)) {
        // warn the user
        warnAboutDraftOption(socketName, "SOCKS user name and password");

        // do not proceed further
        return Definitions::SocketStatusType::OPTION_FAILED;
    }

    // draft options applied successfully
    return Definitions::SocketStatusType::OPENED;
}

} // namespace netcom::SocketOptions

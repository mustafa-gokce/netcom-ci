#include "../../include/PendingSignal.h"

namespace netcom::PendingSignal {

PendingSignal::PendingSignal()
    : opened(false)
{}

PendingSignal::~PendingSignal()
{
    // nothing was opened
    this->close();
}

bool PendingSignal::open()
{
    // a Windows build has no SIGUSR1 and no mask of a thread
    return false;
}

void PendingSignal::close()
{
    // nothing to give back
    this->opened = false;
}

int PendingSignal::wait(zmq_pollitem_t *items,
                        const int itemCount,
                        const int timeoutMilliseconds) const
{
    // zmq_ppoll refuses with ENOTSUP here
    return zmq_ppoll(items, itemCount, timeoutMilliseconds, nullptr);
}

bool PendingSignal::getDelivered() const
{
    // no handler ever runs
    return false;
}

} // namespace netcom::PendingSignal

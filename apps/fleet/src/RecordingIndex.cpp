#include "../include/RecordingIndex.h"

namespace netcom::RecordingIndex {

RecordingIndex::RecordingIndex(const std::string &directory)
    : directory(directory)
    , indexEntries()
    , nextFileNumber(1)
{
    // NETCOM_STUB
}

bool RecordingIndex::load()
{
    // NETCOM_STUB
    return false;
}

bool RecordingIndex::save() const
{
    // NETCOM_STUB
    return false;
}

std::string RecordingIndex::addFile()
{
    // NETCOM_STUB
    return {};
}

void RecordingIndex::addRecord([[maybe_unused]] const std::chrono::milliseconds wallTime)
{
    // NETCOM_STUB
}

size_t RecordingIndex::removeOldFiles([[maybe_unused]] const size_t maximumFileCount)
{
    // NETCOM_STUB
    return 0;
}

const std::vector<IndexEntry> &RecordingIndex::getIndexEntries() const
{
    // NETCOM_STUB
    return this->indexEntries;
}

std::string RecordingIndex::getPath([[maybe_unused]] const std::string &fileName) const
{
    // NETCOM_STUB
    return {};
}

std::string RecordingIndex::getDirectory() const
{
    // NETCOM_STUB
    return {};
}

} // namespace netcom::RecordingIndex

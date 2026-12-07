#ifndef NETCOM_WORKER_SELECTOR_H
#define NETCOM_WORKER_SELECTOR_H

#include <cstddef>
#include <cstdint>
#include <deque>
#include <random>
#include <string_view>
#include <vector>

namespace netcom::WorkerSelector {

/*
 * Selection strategy type.
 */
enum class SelectionStrategyType : uint8_t {
    UNKNOWN = 0,              // unknown selection strategy
    ROUND_ROBIN = 1,          // the next worker with credit in index order
    LEAST_RECENTLY_USED = 2,  // the worker that waited longest in the ready queue
    LEAST_LOADED = 3,         // the worker with the fewest requests in flight (added in L078)
    POWER_OF_TWO_CHOICES = 4, // the less loaded of two seeded random workers (added in L078)
    STICKY_KEY = 5, // the worker of the key, so that one key keeps its order (added in L078)
};

/*
 * Selection strategy type to string.
 */
std::string_view fromSelectionStrategyType(SelectionStrategyType selectionStrategyType);

/*
 * String to selection strategy type.
 */
SelectionStrategyType toSelectionStrategyType(std::string_view selectionStrategyType);

/*
 * Load of a worker.
 */
struct WorkerLoad
{
    uint32_t credit = 0;    // requests that the worker can still take
    uint32_t loadCount = 0; // requests of the worker in flight
    bool active = false;    // worker is known and alive
};

class WorkerSelector final
{
public:
    /*
     * Pure selection of a worker for the next request by credit, without sockets or threads.
     * The seed makes POWER_OF_TWO_CHOICES repeat in tests and examples.
     */
    explicit WorkerSelector(SelectionStrategyType selectionStrategyType, uint32_t seed);
    ~WorkerSelector();

    // delete copy constructor and copy assignment operator
    WorkerSelector(const WorkerSelector &) = delete;
    WorkerSelector &operator=(const WorkerSelector &) = delete;

    // delete move constructor and move assignment operator
    WorkerSelector(WorkerSelector &&) = delete;
    WorkerSelector &operator=(WorkerSelector &&) = delete;

public:
    /*
     * Add a worker without credit and get its index.
     */
    [[nodiscard]] size_t addWorker();

    /*
     * Remove a worker, its index is not used again.
     */
    void removeWorker(size_t workerIndex);

    /*
     * Give a worker credit, the READY message of the worker.
     */
    void addCredit(size_t workerIndex, uint32_t credit);

    /*
     * Select a worker with credit for a request and take one credit from it.
     * Get false when no worker can take the request, STICKY_KEY also when the worker of the key has no credit.
     */
    [[nodiscard]] bool select(uint64_t key, size_t &workerIndex);

    /*
     * Note that a worker answered a request, which returns its credit.
     */
    void setCompleted(size_t workerIndex);

public:
    /*
     * Get the selection strategy.
     */
    [[nodiscard]] SelectionStrategyType getSelectionStrategyType() const;

    /*
     * Get the load of a worker, inactive for an unknown index.
     */
    [[nodiscard]] WorkerLoad getWorkerLoad(size_t workerIndex) const;

    /*
     * Get the number of active workers.
     */
    [[nodiscard]] size_t getWorkerCount() const;

    /*
     * Get the total credit of the active workers.
     */
    [[nodiscard]] uint64_t getCredit() const;

private:
    const SelectionStrategyType selectionStrategyType; // selection strategy
    std::mt19937 randomGenerator;                      // generator of POWER_OF_TWO_CHOICES
    std::vector<WorkerLoad> workerLoads;               // load of every worker by index
    std::deque<size_t> readyQueue;                     // one entry per credit by arrival
    size_t nextWorkerIndex;                            // next index of ROUND_ROBIN
};

} // namespace netcom::WorkerSelector

#endif // NETCOM_WORKER_SELECTOR_H

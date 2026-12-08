#ifndef NETCOM_BROKER_H
#define NETCOM_BROKER_H

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <string_view>
#include <vector>

#include <zmq.hpp>

#include "../../../core/include/Clock.h"
#include "../../../message/include/ControlMessages.h"
#include "../../../message/include/Envelope.h"
#include "../../../patterns/include/HeartbeatTracker.h"
#include "../../../patterns/include/Publisher.h"
#include "../../../patterns/include/WorkerSelector.h"
#include "../../../security/include/ZapHandler.h"
#include "../../../transport/include/Context.h"
#include "../../../transport/include/Reactor.h"
#include "../../../transport/include/ReactorHandler.h"
#include "../../../transport/include/Socket.h"
#include "../../../transport/include/SocketOptions.h"
#include "../include/BrokerJournal.h"
#include "../include/BrokerPair.h"
#include "../include/BrokerSecurity.h"
#include "../include/BrokerStatistics.h"
#include "../include/JobTable.h"
#include "../include/JobqDefinitions.h"
#include "../include/JobqMessages.h"
#include "../include/ServiceQueue.h"

namespace netcom::Broker {

/*
 * Configuration of a broker, the program fills it from its command line and the tests from their fixtures.
 */
struct BrokerConfiguration
{
    std::string brokerName;     // name in the logs, the statistics and the peer state
    std::string clientEndpoint; // endpoint that the client ROUTER binds
    std::string
        tapEndpoint; // endpoint of a tap that the client ROUTER connects to instead, empty for none
    std::string workerEndpoint;     // endpoint that the worker ROUTER binds
    std::string statisticsEndpoint; // endpoint that the statistics PUB binds, empty for none
    std::string stateEndpoint; // endpoint that the peer state PUB binds, empty for a single broker
    std::string peerEndpoint; // endpoint of the peer state PUB of the peer, empty for a single broker
    BrokerPair::PairRoleType pairRoleType
        = BrokerPair::PairRoleType::SINGLE; // role in a Binary Star pair
    std::string journalPath;                // path of the journal, empty for none
    bool flushEveryRecord = true; // flush the journal after every record instead of per batch
    WorkerSelector::SelectionStrategyType selectionStrategyType
        = WorkerSelector::SelectionStrategyType::LEAST_RECENTLY_USED; // worker selection of every service
    std::string keyDirectory; // directory of the keys and the policy file, empty for no CURVE
    uint32_t seed = 1;        // seed of the worker selection
};

/*
 * Worker that the broker knows.
 */
struct WorkerRecord
{
    std::vector<uint8_t> routingId; // routing id of the worker at the worker ROUTER
    std::string workerName;         // name of the worker, unique at the broker
    std::string service;            // service of the worker
    std::string userId;             // ZAP user id of the worker, empty without CURVE
    uint8_t protocolVersion = 0;    // jobq protocol version of the worker
    uint32_t credit = 0;            // jobs that the worker runs at once
    size_t selectorIndex = 0;       // index of the worker in the selector of its service
    JobqDefinitions::WorkerStateType workerStateType
        = JobqDefinitions::WorkerStateType::CONNECTING; // state of the worker
};

/*
 * Client that the broker knows, the routing frames that lead back to it.
 */
struct ClientRecord
{
    std::vector<std::vector<uint8_t>>
        routingFrames;  // routing frames of the client, the tap frame first
    std::string userId; // ZAP user id of the client, empty without CURVE
    std::chrono::milliseconds seenTime
        = std::chrono::milliseconds::zero(); // steady time of the last message of the client
};

class Broker final : public ReactorHandler::ReactorHandler
{
public:
    /*
     * Job broker in one thread: a client ROUTER, a worker ROUTER and a statistics PUB on one reactor.
     * Every service has a bounded queue and a worker selector, workers register for one service with READY.
     * A job is journaled before its ACCEPTED, dispatched by the selector and requeued when its worker is lost.
     * A job is quarantined after its maximum attempts, its result goes only to the client identity that submitted it.
     * Workers are expired after the liveness count of silent heartbeat periods.
     * A drain refuses new jobs with DRAINING, finishes the running ones and flushes the journal.
     */
    explicit Broker(Context::Context &context,
                    const Clock::Clock &clock,
                    const BrokerConfiguration &brokerConfiguration);
    ~Broker() final;

    // delete copy constructor and copy assignment operator
    Broker(const Broker &) = delete;
    Broker &operator=(const Broker &) = delete;

    // delete move constructor and move assignment operator
    Broker(Broker &&) = delete;
    Broker &operator=(Broker &&) = delete;

public:
    /*
     * Load the policy, replay the journal, open the sockets in the calling thread and add them to the reactor.
     * Get false with a warning when a step failed, the broker then holds no open socket.
     */
    [[nodiscard]] bool open(Reactor::Reactor &reactor);

    /*
     * Flush the journal and close every socket.
     */
    void close();

    /*
     * Start a drain: refuse new jobs with DRAINING and keep serving the queued and running ones.
     */
    void startDrain();

    /*
     * Listen for a message of the client ROUTER, the worker ROUTER or the pair.
     */
    void onReceivedMessage(size_t socketIndex, std::vector<zmq::message_t> &frames) final;

    /*
     * Flush the journal batch, dispatch jobs, expire workers and deadlines and publish the statistics.
     */
    void maintain(std::chrono::milliseconds currentTime) final;

public:
    /*
     * Get whether a drain finished: no job queued or running and the journal flushed, or the drain timeout passed.
     */
    [[nodiscard]] bool getDrained() const;

    /*
     * Get whether the broker must stop: a fatal pair event or a journal that can not be written.
     */
    [[nodiscard]] bool getFatal() const;

    /*
     * Get the Binary Star state of the broker, ACTIVE for a single broker.
     */
    [[nodiscard]] JobqDefinitions::PairStateType getPairStateType() const;

    /*
     * Get the counters of the broker for the control endpoint.
     */
    [[nodiscard]] std::vector<ControlMessages::ControlStatistic> getControlStatistics() const;

    /*
     * Get the counters of every service.
     */
    [[nodiscard]] std::vector<JobqMessages::ServiceStatistic> getServiceStatistics() const;

    /*
     * Get the number of jobs in a state.
     */
    [[nodiscard]] size_t getJobCount(JobqDefinitions::JobStateType jobStateType) const;

    /*
     * Get the number of live workers.
     */
    [[nodiscard]] size_t getWorkerCount() const;

    /*
     * Get the value of a counter.
     */
    [[nodiscard]] uint64_t getCount(BrokerStatistics::CounterType counterType) const;

    /*
     * Get the bound endpoint of the client ROUTER, the tap endpoint when a tap is in front.
     */
    [[nodiscard]] std::string getClientEndpoint() const;

    /*
     * Get the bound endpoint of the worker ROUTER.
     */
    [[nodiscard]] std::string getWorkerEndpoint() const;

    /*
     * Get the bound endpoint of the statistics PUB, empty without one.
     */
    [[nodiscard]] std::string getStatisticsEndpoint() const;

    /*
     * Get the bound endpoint of the peer state PUB, empty for a single broker.
     */
    [[nodiscard]] std::string getStateEndpoint() const;

private:
    /*
     * Handle a message of a client: SUBMIT, CREDIT and HEARTBEAT, anything else gets an error response.
     */
    void onClientMessage(std::vector<zmq::message_t> &frames);

    /*
     * Handle a message of a worker: READY, RESULT, CHUNK, HEARTBEAT and DISCONNECT.
     */
    void onWorkerMessage(std::vector<zmq::message_t> &frames);

    /*
     * Accept, refuse or answer a submission, the mmi services are answered at once.
     */
    void onSubmitRequest(const std::string &clientName,
                         const Envelope::Envelope &envelope,
                         std::chrono::milliseconds currentTime);

    /*
     * Register a worker for its service after the version, the policy and the service count are checked.
     */
    void onReadyMessage(const std::vector<uint8_t> &routingId,
                        const std::string &userId,
                        const Envelope::Envelope &envelope,
                        std::chrono::milliseconds currentTime);

    /*
     * Finish a job with the result of its worker and forward the result to its client.
     */
    void onResultMessage(const std::string &workerName,
                         const Envelope::Envelope &envelope,
                         std::chrono::milliseconds currentTime);

    /*
     * Hand queued jobs to the workers with credit, service by service.
     */
    void dispatchJobs(std::chrono::milliseconds currentTime);

    /*
     * Forget a worker, requeue its jobs or quarantine the ones at their maximum attempts.
     */
    void removeWorker(const std::string &workerName, std::chrono::milliseconds currentTime);

    /*
     * Fail the queued jobs whose deadline passed and tell their clients.
     */
    void expireJobs(std::chrono::milliseconds currentTime);

    /*
     * Send frames to a client by its routing frames, false when the client is gone.
     */
    [[nodiscard]] bool sendToClient(const std::string &clientName,
                                    std::vector<zmq::message_t> &frames);

    /*
     * Send frames to a worker by its routing id, false when the worker is gone.
     */
    [[nodiscard]] bool sendToWorker(const std::vector<uint8_t> &routingId,
                                    std::vector<zmq::message_t> &frames);

    /*
     * Publish a trace event of a traced job.
     */
    void publishTrace(const JobTable::Job &job,
                      JobqDefinitions::JobEventType jobEventType,
                      JobqDefinitions::JobqStatusType jobqStatusType);

private:
    Context::Context &context;                     // reference to context
    const Clock::Clock &clock;                     // reference for clock
    const BrokerConfiguration brokerConfiguration; // configuration of the broker
    Socket::Socket clientSocket;                   // ROUTER of the clients
    Socket::Socket workerSocket;                   // ROUTER of the workers
    Publisher::Publisher statisticsPublisher;      // PUB of the statistics and the traces
    BrokerPair::BrokerPair brokerPair;             // state of the Binary Star pair
    ZapHandler::ZapHandler zapHandler; // ZAP handler of the context, started with keys only
    BrokerSecurity::BrokerSecurity brokerSecurity;       // policy and quotas
    BrokerStatistics::BrokerStatistics brokerStatistics; // counters and waiting times
    BrokerJournal::BrokerJournal brokerJournal;          // journal of the accepted jobs
    JobTable::JobTable jobTable;                         // jobs by client identity and job id
    HeartbeatTracker::HeartbeatTracker heartbeatTracker; // liveness of the workers by name
    std::map<std::string, ServiceQueue::ServiceQueue> serviceQueues;       // queue of every service
    std::map<std::string, WorkerSelector::WorkerSelector> workerSelectors; // selector of every service
    std::map<std::string, WorkerRecord> workerRecords;                     // workers by name
    std::map<std::string, ClientRecord> clientRecords;                     // clients by identity
    size_t clientSocketIndex;                    // reactor index of the client ROUTER
    size_t workerSocketIndex;                    // reactor index of the worker ROUTER
    bool opened;                                 // sockets are open
    bool draining;                               // drain started
    bool fatal;                                  // broker must stop
    std::chrono::milliseconds drainStartTime;    // steady time at which the drain started
    std::chrono::milliseconds lastHeartbeatTime; // steady time of the last heartbeats to the workers
    uint64_t heartbeatCounter;                   // heartbeats sent to the workers
};

} // namespace netcom::Broker

#endif // NETCOM_BROKER_H

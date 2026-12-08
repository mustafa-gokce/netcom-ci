#ifndef NETCOM_DEVICE_FLEET_H
#define NETCOM_DEVICE_FLEET_H

#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <map>
#include <memory>
#include <mutex>
#include <random>
#include <string>
#include <string_view>
#include <vector>

#include <zmq.hpp>

#include "../../../core/include/Clock.h"
#include "../../../core/include/RetryPolicy.h"
#include "../../../core/include/RetryReport.h"
#include "../../../patterns/include/Publisher.h"
#include "../../../patterns/include/RequestClient.h"
#include "../../../patterns/include/RequestHandler.h"
#include "../../../patterns/include/RouterServer.h"
#include "../../../patterns/include/ServerHandler.h"
#include "../../../patterns/include/ShardMap.h"
#include "../../../transport/include/Context.h"
#include "../../../transport/include/GenericWorker.h"
#include "../../../transport/include/Reactor.h"
#include "../../../transport/include/Socket.h"
#include "../include/FirmwareDownloader.h"
#include "../include/FleetDefinitions.h"
#include "../include/FleetMessages.h"
#include "../include/FleetSettings.h"

namespace netcom::DeviceFleet {

/*
 * Configuration of a simulated fleet: its devices, its sensors, its randomness and the endpoints of its paths.
 */
struct DeviceFleetConfiguration
{
    size_t firstSiteNumber = 1;                           // number of the first site
    size_t siteCount = FleetSettings::DEFAULT_SITE_COUNT; // sites that the devices spread over
    size_t firstDeviceNumber = 1;                         // number of the first device of a site
    size_t deviceCount = FleetSettings::DEFAULT_DEVICE_COUNT; // devices of the process
    size_t sensorCount = FleetSettings::DEFAULT_SENSOR_COUNT; // sensors of every device
    uint32_t sampleRate = FleetSettings::DEFAULT_SAMPLE_RATE; // samples per second of every sensor
    uint32_t seed = 1; // seed of the jitter, bursts and dropouts
    uint32_t burstChancePerMille
        = FleetSettings::BURST_CHANCE_PER_MILLE; // chance of a burst per device and second
    uint32_t dropoutChancePerMille
        = FleetSettings::DROPOUT_CHANCE_PER_MILLE; // chance of a dropout per device and second
    std::vector<std::string>
        liveEndpoints; // ingest XSUB of every proxy node that a live PUB connects to, a device uses one by shard
    std::string
        liveBindEndpoint; // endpoint that the live PUB binds as well, only with one proxy node, empty for none
    std::vector<std::string>
        durableEndpoints;         // durable PULL of every proxy node, empty for no durable path
    std::string presenceEndpoint; // presence PULL of the registry, empty for none
    std::string commandEndpoint;  // endpoint that the command ROUTER binds, empty for none
    std::string rolloutEndpoint;  // ROUTER of the rollout server, empty for none
    std::string announceEndpoint; // public XPUB of the proxy for the manifests, empty for none
    FleetDefinitions::BatchLayoutType batchLayoutType
        = FleetDefinitions::BatchLayoutType::COLUMN; // layout of the durable batches
    FleetDefinitions::NumberType numberType = FleetDefinitions::NumberType::
        UNKNOWN; // number type of the columns, UNKNOWN for that of each sensor
    std::string firmwareVersion = "1.0.0"; // firmware version that every device starts with
    std::string keyDirectory; // key files of every device for the secured mode, empty for plain sockets
    std::string serverPublicKey; // Z85 public key of the proxy for the secured mode
};

/*
 * State of one simulated device.
 */
struct SimulatedDevice
{
    std::string deviceName;  // name of the device, the prefix of its topics
    size_t shardIndex = 0;   // index of the proxy node of the device
    uint32_t sampleRate = 0; // samples per second of every sensor, changed by a command
    std::chrono::milliseconds nextSampleTime
        = std::chrono::milliseconds::zero(); // steady time of the next sample round
    std::chrono::milliseconds burstEndTime
        = std::chrono::milliseconds::zero(); // steady time at which a burst ends
    std::chrono::milliseconds dropoutEndTime
        = std::chrono::milliseconds::zero(); // steady time at which a dropout ends
    std::chrono::milliseconds nextBatchTime
        = std::chrono::milliseconds::zero(); // steady time of the next durable batch
    std::chrono::milliseconds nextPresenceTime
        = std::chrono::milliseconds::zero();              // steady time of the next presence update
    std::vector<FleetMessages::SampleValue> batchSamples; // samples that wait for the next batch
    uint64_t batchSequence = 0;  // sequence of the last batch of the device
    std::string firmwareVersion; // firmware version that the device runs
};

/*
 * Durable batch that waits for the PUSH socket of its proxy node.
 */
struct PendingBatch
{
    std::string deviceName;             // name of the device of the batch
    std::vector<uint8_t> envelopeBytes; // envelope of the batch
    uint32_t attemptCount = 0;          // sends that the socket refused
    std::chrono::milliseconds firstAttemptTime
        = std::chrono::milliseconds::zero(); // steady time of the first send
    std::chrono::milliseconds nextAttemptTime
        = std::chrono::milliseconds::zero(); // steady time of the next send
};

class DeviceFleet final : public GenericWorker::GenericWorker,
                          public ServerHandler::ServerHandler,
                          public RequestHandler::RequestHandler
{
public:
    /*
     * Thousands of simulated devices in one thread: devices are topics on one PUB and one PUSH per proxy node.
     * Every device samples its sensors at its rate with seeded jitter, bursts and dropouts.
     * So the same seed gives the same stream on every run and platform.
     * Samples go on the live path at once, stamped with the wall clock, and on the durable path in batches.
     * A durable batch that the PUSH refuses waits for the retry policy, sent with dontwait and never blocking.
     * A batch whose retries are exhausted is given up, counted and reported with a retry report.
     * A device renews its presence with the registry and says OFFLINE when the fleet stops.
     * The command ROUTER changes the rate of a device, the rollout path fetches firmware images over DEALER.
     * In the secured mode every device has its own PUB and CURVE key, up to the maximum secured devices.
     */
    explicit DeviceFleet(Context::Context &context,
                         const Clock::Clock &clock,
                         std::string_view name,
                         const DeviceFleetConfiguration &deviceFleetConfiguration);
    ~DeviceFleet() final;

    // delete copy constructor and copy assignment operator
    DeviceFleet(const DeviceFleet &) = delete;
    DeviceFleet &operator=(const DeviceFleet &) = delete;

    // delete move constructor and move assignment operator
    DeviceFleet(DeviceFleet &&) = delete;
    DeviceFleet &operator=(DeviceFleet &&) = delete;

public:
    /*
     * Start a dropout of a device for a duration from another thread, the fleet applies it in its thread.
     * A device in a dropout sends nothing, its rollout transfer stops and resumes after the dropout.
     */
    void requestDropout(const std::string &deviceName, std::chrono::milliseconds duration);

    /*
     * Get the names of the devices in the order of their sites and numbers.
     */
    [[nodiscard]] std::vector<std::string> getDeviceNames() const;

    /*
     * Get the samples per second of a device, 0 for an unknown device, read under a lock.
     */
    [[nodiscard]] uint32_t getSampleRate(const std::string &deviceName) const;

    /*
     * Get the firmware version that a device runs, empty for an unknown device, read under a lock.
     */
    [[nodiscard]] std::string getFirmwareVersion(const std::string &deviceName) const;

    /*
     * Get the rollout state of a device, UNKNOWN for an unknown device, read under a lock.
     */
    [[nodiscard]] FleetDefinitions::RolloutStateType getRolloutStateType(
        const std::string &deviceName) const;

    /*
     * Get the number of samples published on the live path.
     */
    [[nodiscard]] uint64_t getSampleCount() const;

    /*
     * Get the number of durable batches that a proxy node took.
     */
    [[nodiscard]] uint64_t getBatchCount() const;

    /*
     * Get the number of durable batches that were given up after their retries.
     */
    [[nodiscard]] uint64_t getGivenUpBatchCount() const;

    /*
     * Get the number of commands that the devices answered.
     */
    [[nodiscard]] uint64_t getCommandCount() const;

    /*
     * Get the number of devices in a dropout.
     */
    [[nodiscard]] size_t getDropoutCount() const;

    /*
     * Get the text of the last retry report, empty before the first one.
     */
    [[nodiscard]] std::string getLastRetryReportText() const;

    /*
     * Get the bound endpoint of the command channel, empty without one.
     */
    [[nodiscard]] std::string getCommandEndpoint() const;

    /*
     * Get the bound endpoint of the live PUB, empty without a bind endpoint.
     */
    [[nodiscard]] std::string getLiveEndpoint() const;

    /*
     * Listen for a command of the command channel and answer it with the state of the device.
     */
    [[nodiscard]] Definitions::MessageStatusType onReceivedRequest(
        const netcom::ServerHandler::PeerRequest &peerRequest, std::vector<uint8_t> &response) final;

    /*
     * Listen for a manifest or a chunk of the rollout server and hand it to the downloader of its device.
     */
    void onReceivedResponse(uint64_t requestId,
                            uint16_t messageType,
                            const std::vector<uint8_t> &body) final;

    /*
     * Listen for a rollout request whose retries are exhausted and fail the download of its device.
     */
    void onReceivedRetryReport(const RetryReport::RetryReport &retryReport) final;

protected:
    /*
     * Open the live, durable, presence, command and rollout sockets in the thread of the fleet.
     */
    [[nodiscard]] bool openSockets(Reactor::Reactor &reactor) final;

    /*
     * Say OFFLINE for every device and close the sockets.
     */
    void closeSockets() final;

    /*
     * Hand a message of the command channel, the rollout client or the manifest subscriber to its owner.
     */
    void onReceivedMessage(size_t socketIndex, std::vector<zmq::message_t> &frames) final;

    /*
     * Sample every device that is due, send the due batches and presence updates and retry the refused batches.
     * Start and end bursts and dropouts and drive the rollout downloads.
     */
    void maintain(std::chrono::milliseconds currentTime) final;

private:
    /*
     * Create the devices of the configuration with their shards and their first times.
     */
    void createDevices();

    /*
     * Publish one sample round of a device on the live path and keep the samples for its batch.
     */
    void sampleDevice(SimulatedDevice &simulatedDevice, std::chrono::milliseconds currentTime);

    /*
     * Build the batch of a device in its layout and queue it for its proxy node.
     */
    void queueBatch(SimulatedDevice &simulatedDevice, std::chrono::milliseconds currentTime);

    /*
     * Send the queued batches whose time came, a refused send waits for the retry policy.
     */
    void sendPendingBatches(std::chrono::milliseconds currentTime);

    /*
     * Send the presence update of a device.
     */
    void sendPresence(const SimulatedDevice &simulatedDevice,
                      FleetDefinitions::PresenceStateType presenceStateType);

    /*
     * Start and end the bursts and dropouts of the devices from the generator and the requests.
     */
    void updateBurstsAndDropouts(std::chrono::milliseconds currentTime);

    /*
     * Send the chunk requests and the status reports that the downloaders want.
     */
    void driveDownloads(std::chrono::milliseconds currentTime);

private:
    const DeviceFleetConfiguration deviceFleetConfiguration; // devices, randomness and endpoints
    std::mt19937 generator;                                  // generator of the seed
    std::vector<SimulatedDevice> simulatedDevices;           // devices in the order of their names
    std::map<std::string, size_t> deviceIndexes;             // index of every device by name
    ShardMap::ShardMap shardMap;                             // proxy node of every device prefix
    std::vector<std::unique_ptr<Publisher::Publisher>>
        livePublishers; // one PUB per proxy node, or one per device in the secured mode
    std::vector<std::unique_ptr<Socket::Socket>> durableSockets; // one PUSH per proxy node
    std::vector<std::deque<PendingBatch>> pendingBatches;      // batches that wait, per proxy node
    std::unique_ptr<Socket::Socket> presenceSocket;            // PUSH to the registry
    std::unique_ptr<RouterServer::RouterServer> commandServer; // ROUTER of the command channel
    std::unique_ptr<RequestClient::RequestClient> rolloutClient; // DEALER to the rollout server
    std::unique_ptr<Socket::Socket> announceSocket; // SUB of the manifests of the sites
    std::map<std::string, std::unique_ptr<FirmwareDownloader::FirmwareDownloader>>
        firmwareDownloaders;                         // downloader of every device in a rollout
    std::map<uint64_t, std::string> rolloutRequests; // device of every rollout request in flight
    RetryPolicy::RetryPolicy retryPolicy;            // backoff of the refused batches
    size_t commandIndex;                             // reactor index of the command channel
    size_t rolloutIndex;                             // reactor index of the rollout client
    size_t announceIndex;                            // reactor index of the manifest subscriber
    mutable std::mutex stateMutex;                   // lock of the state that other threads read
    std::map<std::string, std::chrono::milliseconds>
        requestedDropouts;                               // dropouts asked by another thread
    std::map<std::string, uint32_t> sampleRates;         // rate of every device for other threads
    std::map<std::string, std::string> firmwareVersions; // firmware of every device for other threads
    std::map<std::string, FleetDefinitions::RolloutStateType>
        rolloutStateTypes;                   // rollout state of every device for other threads
    std::string lastRetryReportText;         // text of the last retry report
    std::string boundCommandEndpoint;        // bound endpoint of the command channel
    std::string boundLiveEndpoint;           // bound endpoint of the live PUB in the bind mode
    std::atomic<uint64_t> sampleCount;       // samples published
    std::atomic<uint64_t> batchCount;        // batches that a node took
    std::atomic<uint64_t> givenUpBatchCount; // batches given up after their retries
    std::atomic<uint64_t> commandCount;      // commands answered
    std::atomic<size_t> dropoutCount;        // devices in a dropout
};

} // namespace netcom::DeviceFleet

#endif // NETCOM_DEVICE_FLEET_H

# restrict outdated cmake versions
cmake_minimum_required(VERSION 3.16)

# set version numbers
set(APP_VERSION_MAJOR 1)
set(APP_VERSION_MINOR 0)
set(APP_VERSION_BUILD 0)

# set project name
set(PROJECT_NAME netcom)

# options for message limits
set(MAXIMUM_MESSAGE_SIZE 65536)
set(MAXIMUM_FRAME_COUNT 8)
set(MAXIMUM_ARRAY_SIZE 4096)
set(MAXIMUM_MAP_SIZE 64)
set(MAXIMUM_STRING_SIZE 4096)
set(MAXIMUM_BINARY_SIZE 61440)
set(MAXIMUM_EXTENSION_SIZE 16)
set(MAXIMUM_NESTING_DEPTH 8)
set(MAXIMUM_PENDING_REQUESTS 64)

# options for the draft API of libzmq
set(LET_USE_DRAFT_API OFF)

#####################
# DO NOT EDIT BELOW #
#####################

# check if this is the main project
set(NETCOM_IS_MAIN_PROJECT OFF)
if (CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR)
    set(NETCOM_IS_MAIN_PROJECT ON)
endif()

# build options
option(NETCOM_BUILD_BINARIES "Build the binaries in the project" ${NETCOM_IS_MAIN_PROJECT})
option(NETCOM_BUILD_TESTS    "Build the tests in the project"    ${NETCOM_IS_MAIN_PROJECT})

# set project name, C is the language of libsodium and SQLite
project(${PROJECT_NAME} LANGUAGES C CXX)

# get build number
if (DEFINED ENV{GITHUB_RUN_NUMBER})
    set(APP_VERSION_BUILD "$ENV{GITHUB_RUN_NUMBER}")
endif()

# get git hash
if (DEFINED ENV{GITHUB_SHA} AND NETCOM_IS_MAIN_PROJECT)
    set(APP_GIT_HASH "$ENV{GITHUB_SHA}")
else()
    execute_process(
        COMMAND git rev-parse HEAD
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        OUTPUT_VARIABLE GIT_HASH_OUTPUT
        OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET
    )
    set(APP_GIT_HASH ${GIT_HASH_OUTPUT})
endif()
if (NOT APP_GIT_HASH)
    set(APP_GIT_HASH "unknown")
endif()

# set version numbers
set(APP_VERSION_STRING "${APP_VERSION_MAJOR}.${APP_VERSION_MINOR}.${APP_VERSION_BUILD}")

# use C++ 2017
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# let the options of the dependencies honor the set() lines
set(CMAKE_POLICY_DEFAULT_CMP0077 NEW)

# let CMake 4 accept the old minimum version of libzmq, older CMake ignores this
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

# build the libraries of this directory and of the dependencies as static libraries
set(BUILD_SHARED_LIBS OFF)

# get the small message limits of the small limit test build
if (DEFINED ENV{NETCOM_TEST_SMALL_LIMITS} AND "$ENV{NETCOM_TEST_SMALL_LIMITS}")
    set(MAXIMUM_MESSAGE_SIZE 1024)
    set(MAXIMUM_FRAME_COUNT 4)
    set(MAXIMUM_ARRAY_SIZE 16)
    set(MAXIMUM_MAP_SIZE 8)
    set(MAXIMUM_STRING_SIZE 128)
    set(MAXIMUM_BINARY_SIZE 768)
    set(MAXIMUM_EXTENSION_SIZE 16)
    set(MAXIMUM_NESTING_DEPTH 4)
    set(MAXIMUM_PENDING_REQUESTS 4)
endif()

# get the draft API switch of the draft API test build
if (DEFINED ENV{NETCOM_TEST_DRAFT_API})
    set(LET_USE_DRAFT_API "$ENV{NETCOM_TEST_DRAFT_API}")
endif()

# find the install directories and the thread library
include(GNUInstallDirs)
find_package(Threads REQUIRED)

# disable the tests of libsodium
set(SODIUM_DISABLE_TESTS ON)
set(SODIUM_MINIMAL OFF)
set(SODIUM_ENABLE_BLOCKING_RANDOM OFF)

# include libsodium through its CMake wrapper
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/dep/libsodium-cmake)

# let libzmq export its link to libsodium with an installable include directory
set(SODIUM_INCLUDE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/dep/libsodium-cmake/libsodium/src/libsodium/include)
set_target_properties(sodium PROPERTIES INTERFACE_INCLUDE_DIRECTORIES
    "$<BUILD_INTERFACE:${SODIUM_INCLUDE_DIRECTORY}>;$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
)
install(TARGETS sodium EXPORT ${PROJECT_NAME}-sodium-targets ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(DIRECTORY ${SODIUM_INCLUDE_DIRECTORY}/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR} FILES_MATCHING PATTERN "*.h")
install(EXPORT ${PROJECT_NAME}-sodium-targets DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME})
export(EXPORT ${PROJECT_NAME}-sodium-targets FILE ${PROJECT_BINARY_DIR}/${PROJECT_NAME}-sodium-targets.cmake)

# let libzmq find the libsodium target instead of searching with pkg-config
file(WRITE ${PROJECT_BINARY_DIR}/modules/Findsodium.cmake
    "set(SODIUM_FOUND TRUE)\n"
    "set(SODIUM_INCLUDE_DIRS ${SODIUM_INCLUDE_DIRECTORY})\n"
    "set(SODIUM_LIBRARIES sodium)\n"
)
list(INSERT CMAKE_MODULE_PATH 0 ${PROJECT_BINARY_DIR}/modules)

# build libzmq as a static library with CURVE and without its tests, tools and documents
set(BUILD_SHARED OFF)
set(BUILD_STATIC ON)
set(BUILD_TESTS OFF)
set(ENABLE_DRAFTS ${LET_USE_DRAFT_API})
set(ENABLE_CURVE ON)
set(WITH_LIBSODIUM ON)
set(WITH_LIBSODIUM_STATIC ON)
set(ENABLE_LIBSODIUM_RANDOMBYTES_CLOSE OFF)
set(ENABLE_WS OFF)
set(WITH_TLS OFF)
set(WITH_LIBBSD OFF)
set(WITH_DOC OFF)
set(WITH_DOCS OFF)
set(WITH_PERF_TOOL OFF)
set(ENABLE_CPACK OFF)
set(ENABLE_PRECOMPILED OFF)

# include libzmq
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/dep/libzmq)

# check the CURVE security of libzmq
get_directory_property(LIBZMQ_HAVE_CURVE DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/dep/libzmq DEFINITION ZMQ_HAVE_CURVE)
if (NOT LIBZMQ_HAVE_CURVE)
    message(FATAL_ERROR "libzmq was configured without CURVE, check that libsodium is found")
endif()

# get the version of libzmq
get_directory_property(LIBZMQ_VERSION_MAJOR DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/dep/libzmq DEFINITION ZMQ_VERSION_MAJOR)
get_directory_property(LIBZMQ_VERSION_MINOR DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/dep/libzmq DEFINITION ZMQ_VERSION_MINOR)
get_directory_property(LIBZMQ_VERSION_PATCH DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/dep/libzmq DEFINITION ZMQ_VERSION_PATCH)

# disable the tests of cppzmq
set(CPPZMQ_BUILD_TESTS OFF)

# include cppzmq
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/dep/cppzmq)

# use msgpack-c with C++ 2017 and without Boost, its tests, examples and documents
set(MSGPACK_CXX17 ON)
set(MSGPACK_USE_BOOST OFF)
set(MSGPACK_BUILD_DOCS OFF)
set(MSGPACK_BUILD_TESTS OFF)
set(MSGPACK_BUILD_EXAMPLES OFF)

# include msgpack-c
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/dep/msgpack-c)

# create the build include directory that msgpack-c lists, so the missing include directory warning passes
file(MAKE_DIRECTORY ${PROJECT_BINARY_DIR}/dep/msgpack-c/include)

# create SQLite library of the ledger from the amalgamation
if (NETCOM_BUILD_BINARIES OR NETCOM_BUILD_TESTS)
    add_library(${PROJECT_NAME}_sqlite_lib
        ${CMAKE_CURRENT_SOURCE_DIR}/dep/sqlite-amalgamation/sqlite3.c
    )
    target_compile_definitions(${PROJECT_NAME}_sqlite_lib PRIVATE
        SQLITE_THREADSAFE=1
        SQLITE_DQS=0
        SQLITE_DEFAULT_FOREIGN_KEYS=1
        SQLITE_OMIT_LOAD_EXTENSION=1
        $<$<PLATFORM_ID:Windows>:_WIN32_WINNT=0x0A00>
    )
    target_include_directories(${PROJECT_NAME}_sqlite_lib SYSTEM INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/dep/sqlite-amalgamation
    )
    target_link_libraries(${PROJECT_NAME}_sqlite_lib PRIVATE
        Threads::Threads
    )
endif()

# disable file prefix check
set(CATCH_ENABLE_REPRODUCIBLE_BUILD OFF)

# disable Catch2 extra build targets
set(CATCH_DEVELOPMENT_BUILD OFF)
set(CATCH_INSTALL_DOCS OFF)
set(CATCH_INSTALL_EXTRAS OFF)

# include external library dependencies
if (NETCOM_BUILD_TESTS)
    add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/dep/Catch2)
endif()

# function to create a wrapper target of a dependency library with its include directories as system includes
function(add_wrapper_target NAME LIBRARY)
    # create the interface target
    add_library(${PROJECT_NAME}_${NAME} INTERFACE)

    # add the include directories after the library for the build and the include directory of the installed package
    foreach (DIRECTORY ${ARGN})
        target_include_directories(${PROJECT_NAME}_${NAME} SYSTEM INTERFACE
            $<BUILD_INTERFACE:${DIRECTORY}>
        )
    endforeach()
    target_include_directories(${PROJECT_NAME}_${NAME} SYSTEM INTERFACE
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
    )

    # link the dependency library
    target_link_libraries(${PROJECT_NAME}_${NAME} INTERFACE
        ${LIBRARY}
    )
endfunction()

# ZeroMQ, MessagePack and libsodium headers as system includes
add_wrapper_target(zeromq cppzmq-static
    ${CMAKE_CURRENT_SOURCE_DIR}/dep/libzmq/include
    ${CMAKE_CURRENT_SOURCE_DIR}/dep/cppzmq
)
add_wrapper_target(messagepack msgpack-cxx ${CMAKE_CURRENT_SOURCE_DIR}/dep/msgpack-c/include)
add_wrapper_target(sodium sodium ${SODIUM_INCLUDE_DIRECTORY})

# privately reusable settings
add_library(${PROJECT_NAME}_settings INTERFACE)
target_compile_definitions(${PROJECT_NAME}_settings INTERFACE
    MAXIMUM_MESSAGE_SIZE=${MAXIMUM_MESSAGE_SIZE}
    MAXIMUM_FRAME_COUNT=${MAXIMUM_FRAME_COUNT}
    MAXIMUM_ARRAY_SIZE=${MAXIMUM_ARRAY_SIZE}
    MAXIMUM_MAP_SIZE=${MAXIMUM_MAP_SIZE}
    MAXIMUM_STRING_SIZE=${MAXIMUM_STRING_SIZE}
    MAXIMUM_BINARY_SIZE=${MAXIMUM_BINARY_SIZE}
    MAXIMUM_EXTENSION_SIZE=${MAXIMUM_EXTENSION_SIZE}
    MAXIMUM_NESTING_DEPTH=${MAXIMUM_NESTING_DEPTH}
    MAXIMUM_PENDING_REQUESTS=${MAXIMUM_PENDING_REQUESTS}
)

# include directory of the libraries for the consumers
target_include_directories(${PROJECT_NAME}_settings INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/${PROJECT_NAME}>
)

# require C++ 2017 of the consumers of the libraries
target_compile_features(${PROJECT_NAME}_settings INTERFACE cxx_std_17)

# link the Windows executables without the DLLs of the MinGW runtime
target_link_options(${PROJECT_NAME}_settings INTERFACE $<$<PLATFORM_ID:Windows>:-static>)

# version numbers of the application library only
add_library(${PROJECT_NAME}_version INTERFACE)
target_compile_definitions(${PROJECT_NAME}_version INTERFACE
    APP_VERSION_MAJOR=${APP_VERSION_MAJOR}
    APP_VERSION_MINOR=${APP_VERSION_MINOR}
    APP_VERSION_BUILD=${APP_VERSION_BUILD}
    APP_GIT_HASH="${APP_GIT_HASH}"
    APP_VERSION_STRING="${APP_VERSION_STRING}"
)

# create core library
add_library(${PROJECT_NAME}_core_lib
    core/include/Settings.h core/src/Settings.cpp
    core/include/Definitions.h core/src/Definitions.cpp

    core/include/Clock.h core/src/Clock.cpp
    core/include/HostClock.h core/src/HostClock.cpp
    core/include/Utils.h core/src/Utils.cpp
    core/include/Endpoint.h core/src/Endpoint.cpp

    core/include/RetryPolicy.h core/src/RetryPolicy.cpp
    core/include/RetryReport.h core/src/RetryReport.cpp
    core/include/RateLimiter.h core/src/RateLimiter.cpp
    core/include/CRC32.h core/src/CRC32.cpp
)
target_link_libraries(${PROJECT_NAME}_core_lib PRIVATE
    ${PROJECT_NAME}_settings
)

# create message library
add_library(${PROJECT_NAME}_message_lib
    message/include/MessageInspector.h message/src/MessageInspector.cpp
    message/include/MessageWriter.h message/src/MessageWriter.cpp
    message/include/MessageReader.h message/src/MessageReader.cpp

    message/include/Envelope.h message/src/Envelope.cpp
    message/include/ControlMessages.h message/src/ControlMessages.cpp

    message/include/MessageJournal.h message/src/MessageJournal.cpp
    message/include/MessageStreamReader.h message/src/MessageStreamReader.cpp
)
target_link_libraries(${PROJECT_NAME}_message_lib PRIVATE
    ${PROJECT_NAME}_settings
    ${PROJECT_NAME}_core_lib
    ${PROJECT_NAME}_messagepack
)

# create transport library
add_library(${PROJECT_NAME}_transport_lib
    transport/include/Capability.h transport/src/Capability.cpp
    transport/include/Context.h transport/src/Context.cpp
    transport/include/SocketOptions.h
    transport/include/Socket.h transport/src/Socket.cpp

    transport/include/Poller.h transport/src/Poller.cpp
    transport/include/ReactorHandler.h transport/src/ReactorHandler.cpp
    transport/include/Reactor.h transport/src/Reactor.cpp
    transport/include/ThreadPipe.h transport/src/ThreadPipe.cpp
    transport/include/GenericWorker.h transport/src/GenericWorker.cpp

    transport/include/MonitorHandler.h transport/src/MonitorHandler.cpp
    transport/include/Monitor.h transport/src/Monitor.cpp
    transport/include/Proxy.h transport/src/Proxy.cpp
)
target_link_libraries(${PROJECT_NAME}_transport_lib PRIVATE
    ${PROJECT_NAME}_settings
    ${PROJECT_NAME}_core_lib
    ${PROJECT_NAME}_message_lib
    ${PROJECT_NAME}_zeromq
    ${PROJECT_NAME}_messagepack
    Threads::Threads
)

# create security library
add_library(${PROJECT_NAME}_security_lib
    security/include/CurveKeyPair.h
    security/include/CurveKeys.h security/src/CurveKeys.cpp
    security/include/KeyStore.h security/src/KeyStore.cpp

    security/include/Crypto.h security/src/Crypto.cpp
    security/include/AccessPolicy.h security/src/AccessPolicy.cpp
    security/include/ZapHandler.h security/src/ZapHandler.cpp

    security/include/TokenAuthority.h security/src/TokenAuthority.cpp
)
target_link_libraries(${PROJECT_NAME}_security_lib PRIVATE
    ${PROJECT_NAME}_settings
    ${PROJECT_NAME}_core_lib
    ${PROJECT_NAME}_transport_lib
    ${PROJECT_NAME}_zeromq
    ${PROJECT_NAME}_sodium
)

# create patterns library
add_library(${PROJECT_NAME}_patterns_lib
    patterns/include/RequestHandler.h patterns/src/RequestHandler.cpp
    patterns/include/RequestClient.h patterns/src/RequestClient.cpp

    patterns/include/ServerHandler.h patterns/src/ServerHandler.cpp
    patterns/include/RouterServer.h patterns/src/RouterServer.cpp
    patterns/include/WorkerSelector.h patterns/src/WorkerSelector.cpp
    patterns/include/WorkerPool.h patterns/src/WorkerPool.cpp

    patterns/include/SequenceTracker.h patterns/src/SequenceTracker.cpp
    patterns/include/Publisher.h patterns/src/Publisher.cpp
    patterns/include/SubscriberHandler.h patterns/src/SubscriberHandler.cpp
    patterns/include/Subscriber.h patterns/src/Subscriber.cpp

    patterns/include/HeartbeatTracker.h patterns/src/HeartbeatTracker.cpp
    patterns/include/ControlHandler.h patterns/src/ControlHandler.cpp
    patterns/include/ControlServer.h patterns/src/ControlServer.cpp
    patterns/include/ControlClient.h patterns/src/ControlClient.cpp

    patterns/include/ShardMap.h patterns/src/ShardMap.cpp
    patterns/include/LastValueCache.h patterns/src/LastValueCache.cpp
)
target_link_libraries(${PROJECT_NAME}_patterns_lib PRIVATE
    ${PROJECT_NAME}_settings
    ${PROJECT_NAME}_core_lib
    ${PROJECT_NAME}_message_lib
    ${PROJECT_NAME}_transport_lib
    ${PROJECT_NAME}_security_lib
    ${PROJECT_NAME}_zeromq
    ${PROJECT_NAME}_messagepack
)

# namespaced aliases of the libraries for the consumers
add_library(${PROJECT_NAME}::settings ALIAS ${PROJECT_NAME}_settings)
add_library(${PROJECT_NAME}::version ALIAS ${PROJECT_NAME}_version)
add_library(${PROJECT_NAME}::zeromq ALIAS ${PROJECT_NAME}_zeromq)
add_library(${PROJECT_NAME}::messagepack ALIAS ${PROJECT_NAME}_messagepack)
add_library(${PROJECT_NAME}::sodium ALIAS ${PROJECT_NAME}_sodium)
add_library(${PROJECT_NAME}::core ALIAS ${PROJECT_NAME}_core_lib)
add_library(${PROJECT_NAME}::message ALIAS ${PROJECT_NAME}_message_lib)
add_library(${PROJECT_NAME}::transport ALIAS ${PROJECT_NAME}_transport_lib)
add_library(${PROJECT_NAME}::security ALIAS ${PROJECT_NAME}_security_lib)
add_library(${PROJECT_NAME}::patterns ALIAS ${PROJECT_NAME}_patterns_lib)

# create common library of the programs, the examples and the tests
if (NETCOM_BUILD_BINARIES OR NETCOM_BUILD_TESTS)
    add_library(${PROJECT_NAME}_common_lib
        apps/common/include/CommonSettings.h apps/common/src/CommonSettings.cpp
        apps/common/include/CommandLine.h apps/common/src/CommandLine.cpp
        apps/common/include/TextTable.h apps/common/src/TextTable.cpp
        apps/common/include/TerminalSequence.h apps/common/src/TerminalSequence.cpp
        apps/common/include/Terminal.h
        apps/common/include/ProgramRunner.h apps/common/src/ProgramRunner.cpp
        apps/common/include/CliApplication.h apps/common/src/CliApplication.cpp
    )

    # add the one source that differs by platform, the terminal reads raw keys and draws with the system calls of its platform
    if (WIN32)
        target_sources(${PROJECT_NAME}_common_lib PRIVATE apps/common/src/windows/Terminal.cpp)
    else()
        target_sources(${PROJECT_NAME}_common_lib PRIVATE apps/common/src/posix/Terminal.cpp)
    endif()
    target_link_libraries(${PROJECT_NAME}_common_lib PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )
endif()

# create ledger library of the banking ledger case study, the only library with SQLite
if (NETCOM_BUILD_BINARIES OR NETCOM_BUILD_TESTS)
    add_library(${PROJECT_NAME}_ledger_lib
        apps/ledger/include/LedgerSettings.h apps/ledger/src/LedgerSettings.cpp
        apps/ledger/include/LedgerDefinitions.h apps/ledger/src/LedgerDefinitions.cpp
        apps/ledger/include/Money.h apps/ledger/src/Money.cpp
        apps/ledger/include/AccountBook.h apps/ledger/src/AccountBook.cpp
        apps/ledger/include/LedgerMessages.h apps/ledger/src/LedgerMessages.cpp
        apps/ledger/include/LedgerDatabase.h apps/ledger/src/LedgerDatabase.cpp
        apps/ledger/include/IdempotencyTable.h apps/ledger/src/IdempotencyTable.cpp
        apps/ledger/include/AuditChain.h apps/ledger/src/AuditChain.cpp
        apps/ledger/include/LedgerAccess.h apps/ledger/src/LedgerAccess.cpp
        apps/ledger/include/SessionTable.h apps/ledger/src/SessionTable.cpp
        apps/ledger/include/ResponseCollector.h apps/ledger/src/ResponseCollector.cpp
        apps/ledger/include/LedgerWorker.h apps/ledger/src/LedgerWorker.cpp
        apps/ledger/include/AuditPublisher.h apps/ledger/src/AuditPublisher.cpp
        apps/ledger/include/LedgerServer.h apps/ledger/src/LedgerServer.cpp
        apps/ledger/include/LedgerClient.h apps/ledger/src/LedgerClient.cpp
        apps/ledger/include/AuditFollower.h apps/ledger/src/AuditFollower.cpp
        apps/ledger/include/ClearingSaga.h apps/ledger/src/ClearingSaga.cpp
        apps/ledger/include/ClearingService.h apps/ledger/src/ClearingService.cpp
        apps/ledger/include/LedgerAdmin.h apps/ledger/src/LedgerAdmin.cpp
    )
    target_link_libraries(${PROJECT_NAME}_ledger_lib PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        ${PROJECT_NAME}_sqlite_lib
        Threads::Threads
    )
endif()

# create jobq library of the job broker case study
if (NETCOM_BUILD_BINARIES OR NETCOM_BUILD_TESTS)
    add_library(${PROJECT_NAME}_jobq_lib
        apps/jobq/include/JobqSettings.h apps/jobq/src/JobqSettings.cpp
        apps/jobq/include/JobqDefinitions.h apps/jobq/src/JobqDefinitions.cpp
        apps/jobq/include/JobqMessages.h apps/jobq/src/JobqMessages.cpp
        apps/jobq/include/JobTable.h apps/jobq/src/JobTable.cpp
        apps/jobq/include/ServiceQueue.h apps/jobq/src/ServiceQueue.cpp
        apps/jobq/include/BrokerJournal.h apps/jobq/src/BrokerJournal.cpp
        apps/jobq/include/BrokerSecurity.h apps/jobq/src/BrokerSecurity.cpp
        apps/jobq/include/BrokerStatistics.h apps/jobq/src/BrokerStatistics.cpp
        apps/jobq/include/BrokerPair.h apps/jobq/src/BrokerPair.cpp
        apps/jobq/include/Broker.h apps/jobq/src/Broker.cpp
        apps/jobq/include/Worker.h apps/jobq/src/Worker.cpp
        apps/jobq/include/JobClientHandler.h apps/jobq/src/JobClientHandler.cpp
        apps/jobq/include/JobClient.h apps/jobq/src/JobClient.cpp
        apps/jobq/include/JobqApplication.h apps/jobq/src/JobqApplication.cpp
    )
    target_link_libraries(${PROJECT_NAME}_jobq_lib PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )
endif()

# create fleet library of the telemetry case study, its programs and its tests
if (NETCOM_BUILD_BINARIES OR NETCOM_BUILD_TESTS)
    add_library(${PROJECT_NAME}_fleet_lib
        apps/fleet/include/FleetSettings.h apps/fleet/src/FleetSettings.cpp
        apps/fleet/include/FleetDefinitions.h apps/fleet/src/FleetDefinitions.cpp
        apps/fleet/include/FleetMessages.h apps/fleet/src/FleetMessages.cpp
        apps/fleet/include/TopicAccessTable.h apps/fleet/src/TopicAccessTable.cpp
        apps/fleet/include/FirmwareDownloader.h apps/fleet/src/FirmwareDownloader.cpp
        apps/fleet/include/DeviceFleet.h apps/fleet/src/DeviceFleet.cpp
        apps/fleet/include/IngestProxy.h apps/fleet/src/IngestProxy.cpp
        apps/fleet/include/DurableIngest.h apps/fleet/src/DurableIngest.cpp
        apps/fleet/include/DeviceRegistry.h apps/fleet/src/DeviceRegistry.cpp
        apps/fleet/include/RegistryMirror.h apps/fleet/src/RegistryMirror.cpp
        apps/fleet/include/RecordingIndex.h apps/fleet/src/RecordingIndex.cpp
        apps/fleet/include/RecordWriter.h apps/fleet/src/RecordWriter.cpp
        apps/fleet/include/Recorder.h apps/fleet/src/Recorder.cpp
        apps/fleet/include/ReplayHandler.h apps/fleet/src/ReplayHandler.cpp
        apps/fleet/include/Replayer.h apps/fleet/src/Replayer.cpp
        apps/fleet/include/AlertRules.h apps/fleet/src/AlertRules.cpp
        apps/fleet/include/Alerter.h apps/fleet/src/Alerter.cpp
        apps/fleet/include/Dashboard.h apps/fleet/src/Dashboard.cpp
        apps/fleet/include/DashboardApplication.h apps/fleet/src/DashboardApplication.cpp
        apps/fleet/include/LegacyFrameDecoder.h apps/fleet/src/LegacyFrameDecoder.cpp
        apps/fleet/include/LegacyGateway.h apps/fleet/src/LegacyGateway.cpp
        apps/fleet/include/FleetSecurity.h apps/fleet/src/FleetSecurity.cpp
        apps/fleet/include/RolloutPlan.h apps/fleet/src/RolloutPlan.cpp
        apps/fleet/include/RolloutServer.h apps/fleet/src/RolloutServer.cpp
    )
    target_link_libraries(${PROJECT_NAME}_fleet_lib PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )
endif()

# create arena library of the multiplayer game server case study, its programs and its tests
if (NETCOM_BUILD_BINARIES OR NETCOM_BUILD_TESTS)
    add_library(${PROJECT_NAME}_arena_lib
        apps/arena/include/ArenaSettings.h apps/arena/src/ArenaSettings.cpp
        apps/arena/include/ArenaDefinitions.h apps/arena/src/ArenaDefinitions.cpp
        apps/arena/include/ArenaMessages.h apps/arena/src/ArenaMessages.cpp
        apps/arena/include/World.h apps/arena/src/World.cpp
        apps/arena/include/TickClock.h apps/arena/src/TickClock.cpp
        apps/arena/include/InputQueue.h apps/arena/src/InputQueue.cpp
        apps/arena/include/SnapshotBuilder.h apps/arena/src/SnapshotBuilder.cpp
        apps/arena/include/InterestFilter.h apps/arena/src/InterestFilter.cpp
        apps/arena/include/ReplayRecorder.h apps/arena/src/ReplayRecorder.cpp
        apps/arena/include/ReplayPlayer.h apps/arena/src/ReplayPlayer.cpp
        apps/arena/include/Room.h apps/arena/src/Room.cpp
        apps/arena/include/RoomSimulation.h apps/arena/src/RoomSimulation.cpp
        apps/arena/include/RoomServer.h apps/arena/src/RoomServer.cpp
        apps/arena/include/SpectatorProxy.h apps/arena/src/SpectatorProxy.cpp
        apps/arena/include/Lobby.h apps/arena/src/Lobby.cpp
        apps/arena/include/ArenaView.h apps/arena/src/ArenaView.cpp
        apps/arena/include/PlayerClient.h apps/arena/src/PlayerClient.cpp
        apps/arena/include/BotClient.h apps/arena/src/BotClient.cpp
    )
    target_link_libraries(${PROJECT_NAME}_arena_lib PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )
endif()

# create example executables
if (NETCOM_BUILD_BINARIES)
    # create hello C API example executable
    add_executable(${PROJECT_NAME}_example_01_hello_c_api
        examples/01_hello_c_api.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_01_hello_c_api PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create hello cppzmq example executable
    add_executable(${PROJECT_NAME}_example_02_hello_cppzmq
        examples/02_hello_cppzmq.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_02_hello_cppzmq PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create context lifecycle example executable
    add_executable(${PROJECT_NAME}_example_03_context_lifecycle
        examples/03_context_lifecycle.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_03_context_lifecycle PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create messages and buffers example executable
    add_executable(${PROJECT_NAME}_example_04_messages_buffers
        examples/04_messages_buffers.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_04_messages_buffers PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create transports example executable
    add_executable(${PROJECT_NAME}_example_05_transports
        examples/05_transports.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_05_transports PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create multipart envelopes example executable
    add_executable(${PROJECT_NAME}_example_06_multipart_envelopes
        examples/06_multipart_envelopes.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_06_multipart_envelopes PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create REQ and REP example executable
    add_executable(${PROJECT_NAME}_example_07_req_rep
        examples/07_req_rep.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_07_req_rep PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create DEALER and ROUTER example executable
    add_executable(${PROJECT_NAME}_example_08_dealer_router
        examples/08_dealer_router.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_08_dealer_router PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create publish and subscribe example executable
    add_executable(${PROJECT_NAME}_example_09_pub_sub
        examples/09_pub_sub.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_09_pub_sub PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create XPUB synchronized start example executable
    add_executable(${PROJECT_NAME}_example_10_xpub_sync_start
        examples/10_xpub_sync_start.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_10_xpub_sync_start PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create pipeline example executable
    add_executable(${PROJECT_NAME}_example_11_pipeline
        examples/11_pipeline.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_11_pipeline PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create PAIR threads example executable
    add_executable(${PROJECT_NAME}_example_12_pair_threads
        examples/12_pair_threads.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_12_pair_threads PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create threaded server example executable
    add_executable(${PROJECT_NAME}_example_13_threaded_server
        examples/13_threaded_server.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_13_threaded_server PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create STREAM HTTP example executable
    add_executable(${PROJECT_NAME}_example_14_stream_http
        examples/14_stream_http.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_14_stream_http PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create backpressure example executable
    add_executable(${PROJECT_NAME}_example_15_backpressure
        examples/15_backpressure.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_15_backpressure PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create heartbeats example executable
    add_executable(${PROJECT_NAME}_example_16_heartbeats
        examples/16_heartbeats.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_16_heartbeats PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create poll and timers example executable
    add_executable(${PROJECT_NAME}_example_17_poll_and_timers
        examples/17_poll_and_timers.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_17_poll_and_timers PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create reactor example executable
    add_executable(${PROJECT_NAME}_example_18_reactor
        examples/18_reactor.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_18_reactor PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create monitor example executable
    add_executable(${PROJECT_NAME}_example_19_monitor
        examples/19_monitor.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_19_monitor PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create MessagePack scalars example executable
    add_executable(${PROJECT_NAME}_example_20_msgpack_scalars
        examples/20_msgpack_scalars.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_20_msgpack_scalars PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create MessagePack containers example executable
    add_executable(${PROJECT_NAME}_example_21_msgpack_containers
        examples/21_msgpack_containers.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_21_msgpack_containers PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create MessagePack pack example executable
    add_executable(${PROJECT_NAME}_example_22_msgpack_pack
        examples/22_msgpack_pack.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_22_msgpack_pack PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create MessagePack unpack example executable
    add_executable(${PROJECT_NAME}_example_23_msgpack_unpack
        examples/23_msgpack_unpack.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_23_msgpack_unpack PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create MessagePack stream and visitor example executable
    add_executable(${PROJECT_NAME}_example_24_msgpack_stream_visitor
        examples/24_msgpack_stream_visitor.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_24_msgpack_stream_visitor PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create MessagePack define example executable
    add_executable(${PROJECT_NAME}_example_25_msgpack_define
        examples/25_msgpack_define.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_25_msgpack_define PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create MessagePack standard adaptors example executable
    add_executable(${PROJECT_NAME}_example_26_msgpack_std_adaptors
        examples/26_msgpack_std_adaptors.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_26_msgpack_std_adaptors PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create MessagePack custom adaptor example executable
    add_executable(${PROJECT_NAME}_example_27_msgpack_custom_adaptor
        examples/27_msgpack_custom_adaptor.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_27_msgpack_custom_adaptor PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create MessagePack dynamic example executable
    add_executable(${PROJECT_NAME}_example_28_msgpack_dynamic
        examples/28_msgpack_dynamic.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_28_msgpack_dynamic PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create message journal example executable
    add_executable(${PROJECT_NAME}_example_29_message_journal
        examples/29_message_journal.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_29_message_journal PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create request client example executable
    add_executable(${PROJECT_NAME}_example_30_request_client
        examples/30_request_client.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_30_request_client PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create router server example executable
    add_executable(${PROJECT_NAME}_example_31_router_server
        examples/31_router_server.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_31_router_server PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create publish-subscribe proxy example executable
    add_executable(${PROJECT_NAME}_example_32_pub_sub_proxy
        examples/32_pub_sub_proxy.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_32_pub_sub_proxy PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create heartbeat and control example executable
    add_executable(${PROJECT_NAME}_example_33_heartbeat_control
        examples/33_heartbeat_control.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_33_heartbeat_control PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create CURVE example executable
    add_executable(${PROJECT_NAME}_example_34_curve
        examples/34_curve.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_34_curve PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create ZAP example executable
    add_executable(${PROJECT_NAME}_example_35_zap
        examples/35_zap.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_35_zap PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create benchmarks example executable
    add_executable(${PROJECT_NAME}_example_36_benchmarks
        examples/36_benchmarks.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_36_benchmarks PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create job pipeline example executable
    add_executable(${PROJECT_NAME}_example_40_job_pipeline
        examples/40_job_pipeline.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_40_job_pipeline PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create zero-copy decode example executable
    add_executable(${PROJECT_NAME}_example_41_zero_copy_decode
        examples/41_zero_copy_decode.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_41_zero_copy_decode PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )
endif()

# create draft API example executable, only in the draft API build
if (NETCOM_BUILD_BINARIES AND LET_USE_DRAFT_API)
    # create RADIO and DISH example executable
    add_executable(${PROJECT_NAME}_example_42_draft_radio_dish
        examples/42_draft_radio_dish.cpp
    )
    target_link_libraries(${PROJECT_NAME}_example_42_draft_radio_dish PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_arena_lib
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )
endif()

# create program executables
if (NETCOM_BUILD_BINARIES)
    # create command line tool executable
    add_executable(${PROJECT_NAME}_cli
        apps/common/programs/netcom_cli.cpp
    )
    target_link_libraries(${PROJECT_NAME}_cli PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_version
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create server executable of a ledger shard
    add_executable(${PROJECT_NAME}_ledger_server
        apps/ledger/programs/netcom_ledger_server.cpp
    )
    target_link_libraries(${PROJECT_NAME}_ledger_server PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_version
        ${PROJECT_NAME}_ledger_lib
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        ${PROJECT_NAME}_sqlite_lib
        Threads::Threads
    )

    # create client executable of the ledger
    add_executable(${PROJECT_NAME}_ledger_client
        apps/ledger/programs/netcom_ledger_client.cpp
    )
    target_link_libraries(${PROJECT_NAME}_ledger_client PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_version
        ${PROJECT_NAME}_ledger_lib
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        ${PROJECT_NAME}_sqlite_lib
        Threads::Threads
    )

    # create audit follower executable of the ledger
    add_executable(${PROJECT_NAME}_ledger_audit
        apps/ledger/programs/netcom_ledger_audit.cpp
    )
    target_link_libraries(${PROJECT_NAME}_ledger_audit PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_version
        ${PROJECT_NAME}_ledger_lib
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        ${PROJECT_NAME}_sqlite_lib
        Threads::Threads
    )

    # create admin executable of the ledger
    add_executable(${PROJECT_NAME}_ledger_admin
        apps/ledger/programs/netcom_ledger_admin.cpp
    )
    target_link_libraries(${PROJECT_NAME}_ledger_admin PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_version
        ${PROJECT_NAME}_ledger_lib
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        ${PROJECT_NAME}_sqlite_lib
        Threads::Threads
    )

    # create clearing service executable of the ledger
    add_executable(${PROJECT_NAME}_ledger_clearing
        apps/ledger/programs/netcom_ledger_clearing.cpp
    )
    target_link_libraries(${PROJECT_NAME}_ledger_clearing PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_version
        ${PROJECT_NAME}_ledger_lib
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        ${PROJECT_NAME}_sqlite_lib
        Threads::Threads
    )

    # create load driver executable of the ledger
    add_executable(${PROJECT_NAME}_ledger_load
        apps/ledger/programs/netcom_ledger_load.cpp
    )
    target_link_libraries(${PROJECT_NAME}_ledger_load PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_version
        ${PROJECT_NAME}_ledger_lib
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        ${PROJECT_NAME}_sqlite_lib
        Threads::Threads
    )

    # create job broker executable
    add_executable(${PROJECT_NAME}_jobq_broker
        apps/jobq/programs/netcom_jobq_broker.cpp
    )
    target_link_libraries(${PROJECT_NAME}_jobq_broker PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_version
        ${PROJECT_NAME}_jobq_lib
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create job worker executable
    add_executable(${PROJECT_NAME}_jobq_worker
        apps/jobq/programs/netcom_jobq_worker.cpp
    )
    target_link_libraries(${PROJECT_NAME}_jobq_worker PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_version
        ${PROJECT_NAME}_jobq_lib
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create job client executable
    add_executable(${PROJECT_NAME}_jobq_client
        apps/jobq/programs/netcom_jobq_client.cpp
    )
    target_link_libraries(${PROJECT_NAME}_jobq_client PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_version
        ${PROJECT_NAME}_jobq_lib
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create job monitor executable
    add_executable(${PROJECT_NAME}_jobq_monitor
        apps/jobq/programs/netcom_jobq_monitor.cpp
    )
    target_link_libraries(${PROJECT_NAME}_jobq_monitor PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_version
        ${PROJECT_NAME}_jobq_lib
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create fleet devices simulator executable of the telemetry case study
    add_executable(${PROJECT_NAME}_fleet_devices
        apps/fleet/programs/netcom_fleet_devices.cpp
    )
    target_link_libraries(${PROJECT_NAME}_fleet_devices PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_version
        ${PROJECT_NAME}_fleet_lib
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create fleet ingest proxy executable of the telemetry case study
    add_executable(${PROJECT_NAME}_fleet_proxy
        apps/fleet/programs/netcom_fleet_proxy.cpp
    )
    target_link_libraries(${PROJECT_NAME}_fleet_proxy PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_version
        ${PROJECT_NAME}_fleet_lib
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create fleet cache, registry and mirror executable of the telemetry case study
    add_executable(${PROJECT_NAME}_fleet_cache
        apps/fleet/programs/netcom_fleet_cache.cpp
    )
    target_link_libraries(${PROJECT_NAME}_fleet_cache PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_version
        ${PROJECT_NAME}_fleet_lib
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create fleet recorder and replayer executable of the telemetry case study
    add_executable(${PROJECT_NAME}_fleet_recorder
        apps/fleet/programs/netcom_fleet_recorder.cpp
    )
    target_link_libraries(${PROJECT_NAME}_fleet_recorder PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_version
        ${PROJECT_NAME}_fleet_lib
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create fleet dashboard executable of the telemetry case study
    add_executable(${PROJECT_NAME}_fleet_dashboard
        apps/fleet/programs/netcom_fleet_dashboard.cpp
    )
    target_link_libraries(${PROJECT_NAME}_fleet_dashboard PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_version
        ${PROJECT_NAME}_fleet_lib
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create fleet alerter executable of the telemetry case study
    add_executable(${PROJECT_NAME}_fleet_alerter
        apps/fleet/programs/netcom_fleet_alerter.cpp
    )
    target_link_libraries(${PROJECT_NAME}_fleet_alerter PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_version
        ${PROJECT_NAME}_fleet_lib
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create fleet administration tool executable of the telemetry case study
    add_executable(${PROJECT_NAME}_fleet_admin
        apps/fleet/programs/netcom_fleet_admin.cpp
    )
    target_link_libraries(${PROJECT_NAME}_fleet_admin PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_version
        ${PROJECT_NAME}_fleet_lib
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create fleet load driver executable of the telemetry case study
    add_executable(${PROJECT_NAME}_fleet_load
        apps/fleet/programs/netcom_fleet_load.cpp
    )
    target_link_libraries(${PROJECT_NAME}_fleet_load PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_version
        ${PROJECT_NAME}_fleet_lib
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create arena room node program executable
    add_executable(${PROJECT_NAME}_arena_room
        apps/arena/programs/netcom_arena_room.cpp
    )
    target_link_libraries(${PROJECT_NAME}_arena_room PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_version
        ${PROJECT_NAME}_arena_lib
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create arena lobby program executable
    add_executable(${PROJECT_NAME}_arena_lobby
        apps/arena/programs/netcom_arena_lobby.cpp
    )
    target_link_libraries(${PROJECT_NAME}_arena_lobby PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_version
        ${PROJECT_NAME}_arena_lib
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create arena terminal player program executable
    add_executable(${PROJECT_NAME}_arena_player
        apps/arena/programs/netcom_arena_player.cpp
    )
    target_link_libraries(${PROJECT_NAME}_arena_player PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_version
        ${PROJECT_NAME}_arena_lib
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create arena bots program executable
    add_executable(${PROJECT_NAME}_arena_bots
        apps/arena/programs/netcom_arena_bots.cpp
    )
    target_link_libraries(${PROJECT_NAME}_arena_bots PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_version
        ${PROJECT_NAME}_arena_lib
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )

    # create arena replay program executable
    add_executable(${PROJECT_NAME}_arena_replay
        apps/arena/programs/netcom_arena_replay.cpp
    )
    target_link_libraries(${PROJECT_NAME}_arena_replay PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_version
        ${PROJECT_NAME}_arena_lib
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        Threads::Threads
    )
endif()

# create fuzz executables (only in the main project with the fuzzer flags passed from outside)
if (NETCOM_IS_MAIN_PROJECT AND CMAKE_CXX_FLAGS MATCHES "fuzzer-no-link")
    # create message reader fuzz executable
    add_executable(${PROJECT_NAME}_fuzz_message_reader
        fuzz/fuzz_MessageReader.cpp
    )
    target_link_options(${PROJECT_NAME}_fuzz_message_reader PRIVATE -fsanitize=fuzzer)
    target_link_libraries(${PROJECT_NAME}_fuzz_message_reader PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_messagepack
    )

    # create envelope fuzz executable
    add_executable(${PROJECT_NAME}_fuzz_envelope
        fuzz/fuzz_Envelope.cpp
    )
    target_link_options(${PROJECT_NAME}_fuzz_envelope PRIVATE -fsanitize=fuzzer)
    target_link_libraries(${PROJECT_NAME}_fuzz_envelope PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_messagepack
    )

    # create message inspector fuzz executable
    add_executable(${PROJECT_NAME}_fuzz_message_inspector
        fuzz/fuzz_MessageInspector.cpp
    )
    target_link_options(${PROJECT_NAME}_fuzz_message_inspector PRIVATE -fsanitize=fuzzer)
    target_link_libraries(${PROJECT_NAME}_fuzz_message_inspector PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_messagepack
    )

    # create message stream reader fuzz executable
    add_executable(${PROJECT_NAME}_fuzz_message_stream_reader
        fuzz/fuzz_MessageStreamReader.cpp
    )
    target_link_options(${PROJECT_NAME}_fuzz_message_stream_reader PRIVATE -fsanitize=fuzzer)
    target_link_libraries(${PROJECT_NAME}_fuzz_message_stream_reader PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_messagepack
    )

    # create ledger messages fuzz executable from the protocol sources of the ledger, without SQLite
    add_executable(${PROJECT_NAME}_fuzz_ledger_messages
        fuzz/fuzz_LedgerMessages.cpp
        apps/ledger/src/LedgerSettings.cpp
        apps/ledger/src/LedgerDefinitions.cpp
        apps/ledger/src/Money.cpp
        apps/ledger/src/AccountBook.cpp
        apps/ledger/src/LedgerMessages.cpp
    )
    target_link_options(${PROJECT_NAME}_fuzz_ledger_messages PRIVATE -fsanitize=fuzzer)
    target_link_libraries(${PROJECT_NAME}_fuzz_ledger_messages PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_messagepack
    )
endif()

# create test executable for auto tests
if (NETCOM_BUILD_TESTS)
    add_executable(${PROJECT_NAME}_test
        tests/test_main.cpp
        tests/TestSupport.h tests/TestSupport.cpp
        tests/MockClock.h
        tests/test_Capability.cpp
        tests/test_Settings.cpp
        tests/test_Definitions.cpp
        tests/test_Clock.cpp
        tests/test_HostClock.cpp
        tests/test_Utils.cpp
        tests/test_Endpoint.cpp
        tests/test_RetryPolicy.cpp
        tests/test_RetryReport.cpp
        tests/test_RateLimiter.cpp
        tests/test_CRC32.cpp

        tests/test_ApiUtilities.cpp
        tests/test_ApiContext.cpp
        tests/test_ApiMessage.cpp
        tests/test_ApiTransport.cpp
        tests/test_ApiOptions.cpp
        tests/test_ApiMultipart.cpp
        tests/test_ApiRequestReply.cpp
        tests/test_ApiDealerRouter.cpp
        tests/test_ApiPubSub.cpp
        tests/test_ApiPipeline.cpp
        tests/test_ApiStream.cpp
        tests/test_ApiHeartbeat.cpp
        tests/test_ApiPoll.cpp
        tests/test_ApiMonitor.cpp
        tests/test_ApiSocketPairs.cpp
        tests/test_ApiMessagePackFormat.cpp
        tests/test_ApiMessagePackPack.cpp
        tests/test_ApiMessagePackUnpack.cpp
        tests/test_ApiMessagePackStream.cpp
        tests/test_ApiProxy.cpp
        tests/test_ApiCurve.cpp
        tests/test_ApiZap.cpp

        tests/test_Context.cpp
        tests/test_Socket.cpp
        tests/test_ThreadPipe.cpp
        tests/test_Delivery.cpp
        tests/test_FlowControl.cpp
        tests/test_Poller.cpp
        tests/test_Reactor.cpp
        tests/test_GenericWorker.cpp
        tests/test_Monitor.cpp
        tests/test_SleepFree.cpp
        tests/test_MessageWriter.cpp
        tests/test_MessageReader.cpp
        tests/test_Envelope.cpp
        tests/test_ControlMessages.cpp
        tests/test_MessageCompatibility.cpp
        tests/test_MessageInspector.cpp
        tests/test_MessageJournal.cpp
        tests/test_MessageStreamReader.cpp
        tests/test_RequestClient.cpp
        tests/test_RouterServer.cpp
        tests/test_WorkerSelector.cpp
        tests/test_WorkerPool.cpp
        tests/test_SequenceTracker.cpp
        tests/test_PublishSubscribe.cpp
        tests/test_Proxy.cpp
        tests/test_HeartbeatTracker.cpp
        tests/test_ControlServer.cpp
        tests/test_CurveKeys.cpp
        tests/test_KeyStore.cpp
        tests/test_Crypto.cpp
        tests/test_AccessPolicy.cpp
        tests/test_ZapHandler.cpp
        tests/test_Pitfalls.cpp
        tests/test_TokenAuthority.cpp
        tests/test_ShardMap.cpp
        tests/test_LastValueCache.cpp

        tests/test_CommandLine.cpp
        tests/test_TextTable.cpp
        tests/test_Terminal.cpp
        tests/test_ProgramRunner.cpp
        tests/test_CliApplication.cpp

        tests/test_LedgerDefinitions.cpp
        tests/test_Money.cpp
        tests/test_AccountBook.cpp
        tests/test_LedgerMessages.cpp
        tests/test_LedgerDatabase.cpp
        tests/test_IdempotencyTable.cpp
        tests/test_AuditChain.cpp
        tests/test_LedgerAccess.cpp
        tests/test_SessionTable.cpp
        tests/test_LedgerWorker.cpp
        tests/test_LedgerAuthorisation.cpp
        tests/test_LedgerServer.cpp
        tests/test_LedgerHostile.cpp
        tests/test_ResponseCollector.cpp
        tests/test_LedgerClient.cpp
        tests/test_AuditPublisher.cpp
        tests/test_AuditFollower.cpp
        tests/test_ClearingSaga.cpp
        tests/test_ClearingService.cpp
        tests/test_LedgerAdmin.cpp

        tests/test_JobqDefinitions.cpp
        tests/test_JobqMessages.cpp
        tests/test_JobTable.cpp
        tests/test_ServiceQueue.cpp
        tests/test_BrokerJournal.cpp
        tests/test_Broker.cpp
        tests/test_BrokerLiveness.cpp
        tests/test_BrokerSecurity.cpp
        tests/test_BrokerStatistics.cpp
        tests/test_BrokerPair.cpp
        tests/test_Worker.cpp
        tests/test_JobClient.cpp
        tests/test_JobqLargeResult.cpp
        tests/test_JobqApplication.cpp

        tests/test_FleetDefinitions.cpp
        tests/test_FleetMessages.cpp
        tests/test_DeviceFleet.cpp
        tests/test_FirmwareDownloader.cpp
        tests/test_TopicAccessTable.cpp
        tests/test_IngestProxy.cpp
        tests/test_DurableIngest.cpp
        tests/test_FleetBackpressure.cpp
        tests/test_IngestProxyTree.cpp
        tests/test_DeviceRegistry.cpp
        tests/test_RegistryMirror.cpp
        tests/test_Dashboard.cpp
        tests/test_RecordingIndex.cpp
        tests/test_Recorder.cpp
        tests/test_Replayer.cpp
        tests/test_AlertRules.cpp
        tests/test_Alerter.cpp
        tests/test_LegacyFrameDecoder.cpp
        tests/test_LegacyGateway.cpp
        tests/test_FleetSecurity.cpp
        tests/test_RolloutPlan.cpp
        tests/test_RolloutServer.cpp

        tests/test_ArenaDefinitions.cpp
        tests/test_ArenaMessages.cpp
        tests/test_World.cpp
        tests/test_TickClock.cpp
        tests/test_InputQueue.cpp
        tests/test_SnapshotBuilder.cpp
        tests/test_InterestFilter.cpp
        tests/test_ReplayRecorder.cpp
        tests/test_Room.cpp
        tests/test_RoomServer.cpp
        tests/test_ArenaCheats.cpp
        tests/test_ArenaView.cpp
        tests/test_PlayerClient.cpp
        tests/test_BotClient.cpp
        tests/test_Lobby.cpp
        tests/test_Spectators.cpp
    )
    target_compile_definitions(${PROJECT_NAME}_test PRIVATE
        NETCOM_TEST_EXPECTED_DRAFT=$<BOOL:${LET_USE_DRAFT_API}>
        NETCOM_TEST_EXPECTED_IPC=$<NOT:$<PLATFORM_ID:Windows>>
        NETCOM_TEST_FLEET_DIRECTORY="${PROJECT_BINARY_DIR}/tests/fleet"
    )

    # the fleet tests write recordings, key files and allow-lists into a directory of the build
    file(MAKE_DIRECTORY ${PROJECT_BINARY_DIR}/tests/fleet)
    target_link_libraries(${PROJECT_NAME}_test PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_ledger_lib
        ${PROJECT_NAME}_jobq_lib
        ${PROJECT_NAME}_fleet_lib
        ${PROJECT_NAME}_arena_lib
        ${PROJECT_NAME}_common_lib
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_message_lib
        ${PROJECT_NAME}_transport_lib
        ${PROJECT_NAME}_security_lib
        ${PROJECT_NAME}_patterns_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_messagepack
        ${PROJECT_NAME}_sodium
        ${PROJECT_NAME}_sqlite_lib
        Threads::Threads
        Catch2::Catch2
    )

    # the draft API tests are built only in the draft API build
    if (LET_USE_DRAFT_API)
        target_sources(${PROJECT_NAME}_test PRIVATE
            tests/test_DraftApi.cpp
        )
    endif()
endif()

# copy the golden files of the tests next to the test executable
if (NETCOM_BUILD_TESTS AND EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_data)
    file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_data DESTINATION ${PROJECT_BINARY_DIR}/tests)
endif()

# introduce test
if (NETCOM_BUILD_TESTS)
    enable_testing()
    add_test(
        NAME ${PROJECT_NAME}_test
        COMMAND ${PROJECT_NAME}_test
        --reporter JUnit::out=test_results_junit.xml
        --reporter xml::out=test_results.xml
        --reporter console
    )

    # the end to end script of netcom_cli runs real processes, it needs the program and the example it talks to
    if (NOT WIN32 AND NETCOM_BUILD_BINARIES)
        add_test(
            NAME ${PROJECT_NAME}_cli_test
            COMMAND ${CMAKE_CURRENT_SOURCE_DIR}/tests/e2e/netcom_cli_test.sh ${PROJECT_BINARY_DIR}
        )
    endif()
endif()

# export the libraries under the names of their aliases
set_target_properties(${PROJECT_NAME}_settings PROPERTIES EXPORT_NAME settings)
set_target_properties(${PROJECT_NAME}_version PROPERTIES EXPORT_NAME version)
set_target_properties(${PROJECT_NAME}_zeromq PROPERTIES EXPORT_NAME zeromq)
set_target_properties(${PROJECT_NAME}_messagepack PROPERTIES EXPORT_NAME messagepack)
set_target_properties(${PROJECT_NAME}_sodium PROPERTIES EXPORT_NAME sodium)
set_target_properties(${PROJECT_NAME}_core_lib PROPERTIES EXPORT_NAME core)
set_target_properties(${PROJECT_NAME}_message_lib PROPERTIES EXPORT_NAME message)
set_target_properties(${PROJECT_NAME}_transport_lib PROPERTIES EXPORT_NAME transport)
set_target_properties(${PROJECT_NAME}_security_lib PROPERTIES EXPORT_NAME security)
set_target_properties(${PROJECT_NAME}_patterns_lib PROPERTIES EXPORT_NAME patterns)

# install the libraries with the include tree of the repository
install(
    TARGETS
    ${PROJECT_NAME}_settings
    ${PROJECT_NAME}_version
    ${PROJECT_NAME}_zeromq
    ${PROJECT_NAME}_messagepack
    ${PROJECT_NAME}_sodium
    ${PROJECT_NAME}_core_lib
    ${PROJECT_NAME}_message_lib
    ${PROJECT_NAME}_transport_lib
    ${PROJECT_NAME}_security_lib
    ${PROJECT_NAME}_patterns_lib
    EXPORT ${PROJECT_NAME}-targets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
foreach (module core message transport security patterns)
    if (EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/${module}/include)
        install(
            DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/${module}/include
            DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/${PROJECT_NAME}/${module}
            FILES_MATCHING PATTERN "*.h"
        )
    endif()
endforeach()
install(
    EXPORT ${PROJECT_NAME}-targets
    NAMESPACE ${PROJECT_NAME}::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
)

# write the package configuration that loads the dependencies before the libraries
file(WRITE ${PROJECT_BINARY_DIR}/${PROJECT_NAME}Config.cmake
    "include(CMakeFindDependencyMacro)\n"
    "include(\${CMAKE_CURRENT_LIST_DIR}/${PROJECT_NAME}-sodium-targets.cmake)\n"
    "find_dependency(Threads)\n"
    "find_dependency(ZeroMQ CONFIG)\n"
    "find_dependency(cppzmq CONFIG)\n"
    "find_dependency(msgpack-cxx CONFIG)\n"
    "include(\${CMAKE_CURRENT_LIST_DIR}/${PROJECT_NAME}-targets.cmake)\n"
)
include(CMakePackageConfigHelpers)
write_basic_package_version_file(${PROJECT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake
    VERSION ${APP_VERSION_MAJOR}.${APP_VERSION_MINOR}.${APP_VERSION_BUILD}
    COMPATIBILITY SameMajorVersion
)
install(
    FILES
    ${PROJECT_BINARY_DIR}/${PROJECT_NAME}Config.cmake
    ${PROJECT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
)

# enable the warnings and the optimizers of the main project
if (NETCOM_IS_MAIN_PROJECT)
    # compiler flag add macro
    macro(add_compiler_flags)
        foreach (flag ${ARGV})
            set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${flag}")
        endforeach()
    endmacro()

    # enable additional warnings
    add_compiler_flags(-Wall)
    add_compiler_flags(-Wextra)
    add_compiler_flags(-Wpedantic)
    add_compiler_flags(-Wconversion)
    add_compiler_flags(-Werror)
    add_compiler_flags(-pedantic-errors)
    add_compiler_flags(-fstrict-aliasing)
    add_compiler_flags(-fvisibility=hidden)
    add_compiler_flags(-fdiagnostics-show-option)
    add_compiler_flags(-Wconversion)
    add_compiler_flags(-Wold-style-cast)
    add_compiler_flags(-Wfloat-equal)
    add_compiler_flags(-Wlogical-op)
    add_compiler_flags(-Wundef)
    add_compiler_flags(-Wredundant-decls)
    add_compiler_flags(-Wwrite-strings)
    add_compiler_flags(-Wpointer-arith)
    add_compiler_flags(-Wcast-qual)
    add_compiler_flags(-Wformat=2)
    add_compiler_flags(-Wswitch-default)
    add_compiler_flags(-Wmissing-include-dirs)
    add_compiler_flags(-Wcast-align)
    add_compiler_flags(-Wnon-virtual-dtor)
    add_compiler_flags(-Wsign-conversion)
    add_compiler_flags(-Wdisabled-optimization)
    add_compiler_flags(-Winvalid-pch)
    add_compiler_flags(-Woverloaded-virtual)
    add_compiler_flags(-Wunused-but-set-variable)
    add_compiler_flags(-Wunused-result)
    add_compiler_flags(-Wsuggest-attribute=format)
    add_compiler_flags(-Wsuggest-attribute=noreturn)
    add_compiler_flags(-Wnoexcept)
    add_compiler_flags(-Wno-missing-field-initializers)
    add_compiler_flags(-Wdouble-promotion)
    add_compiler_flags(-Wtrampolines)
    add_compiler_flags(-Wzero-as-null-pointer-constant)
    add_compiler_flags(-Wvector-operation-performance)
    add_compiler_flags(-Wshift-overflow=2)
    add_compiler_flags(-Wduplicated-cond)
    add_compiler_flags(-Walloc-zero)
    add_compiler_flags(-Walloca)
    add_compiler_flags(-Wduplicated-branches)
    if (CMAKE_BUILD_TYPE STREQUAL "Debug")
        add_compiler_flags(-Wstrict-overflow=2)
        add_compiler_flags(-Wsuggest-attribute=const)
        add_compiler_flags(-Wsuggest-attribute=pure)
        add_compiler_flags(-Wsuggest-final-methods)
        add_compiler_flags(-Wsuggest-final-types)
        add_compiler_flags(-Wno-c++98-compat)
        add_compiler_flags(-Wno-c++98-compat-pedantic)
        add_compiler_flags(-Wno-c++98-compat-bind-to-temporary-copy)
        add_compiler_flags(-Wno-c++98-compat-local-type-template-args)
    endif()

    # add optimizers on builds
    if (CMAKE_BUILD_TYPE STREQUAL "Debug")
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -O0")
    elseif (CMAKE_BUILD_TYPE STREQUAL "Release")
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O2")
    endif()
endif()

# check the compiler of the fuzz executables
if (NETCOM_IS_MAIN_PROJECT AND CMAKE_CXX_FLAGS MATCHES "fuzzer-no-link" AND NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    message(FATAL_ERROR "The fuzz executables need Clang")
endif()

# debug the project
string(SUBSTRING ${APP_GIT_HASH} 0 10 APP_GIT_HASH_SHORT)
message(STATUS "###################################################")
if (NETCOM_IS_MAIN_PROJECT)
    message(STATUS ">>> PROJECT_NAME        : ${PROJECT_NAME}      ")
else()
    message(STATUS ">>> PROJECT_NAME        : ${PROJECT_NAME} (sub)")
endif()
message(STATUS ">>> APP_VERSION_STRING  : ${APP_VERSION_STRING}    ")
message(STATUS ">>> APP_GIT_HASH        : ${APP_GIT_HASH_SHORT}    ")
message(STATUS ">>> CXX_COMPILER        : ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS ">>> LIBZMQ_VERSION      : ${LIBZMQ_VERSION_MAJOR}.${LIBZMQ_VERSION_MINOR}.${LIBZMQ_VERSION_PATCH}")
message(STATUS ">>> LIBZMQ_CURVE        : ${LIBZMQ_HAVE_CURVE}    ")
message(STATUS ">>> LET_USE_DRAFT_API   : ${LET_USE_DRAFT_API}    ")
message(STATUS "###################################################")

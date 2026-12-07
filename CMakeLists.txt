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

# create SQLite library of the programs from the amalgamation
if (NETCOM_BUILD_BINARIES)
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

# ZeroMQ headers as system includes
add_library(${PROJECT_NAME}_zeromq INTERFACE)
target_include_directories(${PROJECT_NAME}_zeromq SYSTEM INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/dep/libzmq/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/dep/cppzmq>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)
target_link_libraries(${PROJECT_NAME}_zeromq INTERFACE
    cppzmq-static
)

# MessagePack headers as system includes
add_library(${PROJECT_NAME}_messagepack INTERFACE)
target_include_directories(${PROJECT_NAME}_messagepack SYSTEM INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/dep/msgpack-c/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)
target_link_libraries(${PROJECT_NAME}_messagepack INTERFACE
    msgpack-cxx
)

# libsodium headers as system includes
add_library(${PROJECT_NAME}_sodium INTERFACE)
target_include_directories(${PROJECT_NAME}_sodium SYSTEM INTERFACE
    $<BUILD_INTERFACE:${SODIUM_INCLUDE_DIRECTORY}>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)
target_link_libraries(${PROJECT_NAME}_sodium INTERFACE
    sodium
)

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
add_library(${PROJECT_NAME}_message_lib INTERFACE)

# create transport library
add_library(${PROJECT_NAME}_transport_lib INTERFACE)

# create security library
add_library(${PROJECT_NAME}_security_lib INTERFACE)

# create patterns library
add_library(${PROJECT_NAME}_patterns_lib INTERFACE)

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
    )
    target_compile_definitions(${PROJECT_NAME}_test PRIVATE
        NETCOM_TEST_EXPECTED_DRAFT=$<BOOL:${LET_USE_DRAFT_API}>
        NETCOM_TEST_EXPECTED_IPC=$<NOT:$<PLATFORM_ID:Windows>>
    )
    target_link_libraries(${PROJECT_NAME}_test PRIVATE
        ${PROJECT_NAME}_settings
        ${PROJECT_NAME}_core_lib
        ${PROJECT_NAME}_zeromq
        ${PROJECT_NAME}_sodium
        Catch2::Catch2
    )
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

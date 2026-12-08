#
# arena_replay_test.ps1
#
# End-to-end test of the arena replays with real processes on 127.0.0.1.
#
# The PowerShell twin of tests/e2e/arena_replay_test.sh for Windows, it builds nothing either and runs the same legs:
# the golden replay of tests/test_data/arena, a live match recorded by a room node with scripted bots and replayed
# without a checksum mismatch, and a cut copy of the live file whose torn tail is skipped and counted.
# Every program binds tcp://127.0.0.1:* and the script reads the bound endpoint from its "Started <Class> on
# <endpoint>" line, so no port is fixed. Every case runs before the exit code is set, 0 means that every case passed.
# It needs PowerShell 7 (pwsh), the Windows PowerShell 5.1 of the system is too old.
#
# usage: tests/e2e/arena_replay_test.ps1 [build directory] [--seconds N] [--seed N]
#

#Requires -Version 7.0

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

# settings with overridable defaults
$SOURCE_DIRECTORY = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$BUILD_DIRECTORY = if ($env:BUILD_DIRECTORY) { $env:BUILD_DIRECTORY } else { Join-Path $SOURCE_DIRECTORY 'build' }
$TIMEOUT_SECONDS = if ($env:TIMEOUT_SECONDS) { [int]$env:TIMEOUT_SECONDS } else { 60 }
$EXECUTABLE_SUFFIX = if ($IsWindows) { '.exe' } else { '' }
$SECONDS_OF_MATCH = '5'
$SEED = '1'

# print the usage text
function print_usage {
    Write-Output 'usage: tests/e2e/arena_replay_test.ps1 [build directory] [--seconds N] [--seed N]'
    Write-Output "  build directory  CMake build directory with the arena programs (default $BUILD_DIRECTORY)"
    Write-Output "  --seconds N      length of the live match in seconds (default $SECONDS_OF_MATCH)"
    Write-Output "  --seed N         seed of the room and the bots of the live match (default $SEED)"
    Write-Output "  TIMEOUT_SECONDS stops a program after that time (default $TIMEOUT_SECONDS)"
}

# parse the arguments
$buildGiven = $false
$index = 0
while ($index -lt $args.Count) {
    $argument = [string]$args[$index]
    if ($argument -eq '--help') {
        print_usage
        exit 0
    }
    if ($argument -eq '--seconds' -or $argument -eq '--seed') {
        if ($index + 1 -ge $args.Count) {
            [Console]::Error.WriteLine("$argument needs a value")
            print_usage
            exit 64
        }
        $value = [string]$args[$index + 1]
        if ($argument -eq '--seconds') { $SECONDS_OF_MATCH = $value } else { $SEED = $value }
        $index += 2
        continue
    }
    if ($argument.StartsWith('-') -or $buildGiven) {
        [Console]::Error.WriteLine("unexpected argument: $argument")
        print_usage
        exit 64
    }
    $BUILD_DIRECTORY = $argument
    $buildGiven = $true
    $index += 1
}
foreach ($value in @($SECONDS_OF_MATCH, $SEED)) {
    if ($value -notmatch '^[0-9]+$') {
        [Console]::Error.WriteLine("--seconds and --seed need a number, got: $value")
        exit 64
    }
}

# NETCOM_STUB
[Console]::Error.WriteLine('arena_replay_test.ps1 is not implemented yet')
exit 1

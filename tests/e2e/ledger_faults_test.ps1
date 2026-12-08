#
# ledger_faults_test.ps1
#
# Chaos test of the ledger through the hostile relay (L069).
#
# The PowerShell twin of tests/e2e/ledger_faults_test.sh for Windows, it prints the same invariant lines.
# Clients send transfers to a server through tools/hostile_relay.py with a profile (flaky, wan, stall, corrupt,
# partition, blackhole) and a seed, while the audit follower follows the feed through a second relay.
# Every request ends with an answer or OUTCOME_UNKNOWN and its retry report; unknown outcomes are retried with
# their request keys after the faults, so every transfer is applied once.
# netcom_ledger_admin check prints the invariant lines, and verify-audit checks the store of the follower.
# It needs PowerShell 7 (pwsh), the Windows PowerShell 5.1 of the system is too old.
#
# usage: tests/e2e/ledger_faults_test.ps1 [build directory] [--relay PROFILE] [--seed SEED]
#

#Requires -Version 7.0

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

# settings with overridable defaults
$SOURCE_DIRECTORY = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$BUILD_DIRECTORY = if ($env:BUILD_DIRECTORY) { $env:BUILD_DIRECTORY } else { Join-Path $SOURCE_DIRECTORY 'build' }
$TIMEOUT_SECONDS = if ($env:TIMEOUT_SECONDS) { [int]$env:TIMEOUT_SECONDS } else { 120 }
$RELAY_PROFILE = if ($env:RELAY_PROFILE) { $env:RELAY_PROFILE } else { 'flaky' }
$SEED = if ($env:SEED) { $env:SEED } else { '7' }

# print the usage text
function print_usage {
    Write-Output 'usage: tests/e2e/ledger_faults_test.ps1 [build directory] [--relay PROFILE] [--seed SEED]'
    Write-Output "  build directory  CMake build directory with the ledger programs (default $BUILD_DIRECTORY)"
    Write-Output "  --relay PROFILE  profile of tools/hostile_relay.py (default $RELAY_PROFILE)"
    Write-Output "  --seed SEED      seed of the relay and of the amounts (default $SEED)"
    Write-Output "  TIMEOUT_SECONDS stops a program after that time (default $TIMEOUT_SECONDS)"
}

# check the arguments
$index = 0
while ($index -lt $args.Count) {
    $argument = $args[$index]
    if ($argument -eq '--help') {
        print_usage
        exit 0
    }
    if ($argument -eq '--relay' -and $index + 1 -lt $args.Count) {
        $RELAY_PROFILE = $args[$index + 1]
        $index += 2
        continue
    }
    if ($argument -eq '--seed' -and $index + 1 -lt $args.Count) {
        $SEED = $args[$index + 1]
        $index += 2
        continue
    }
    if ($argument.StartsWith('-')) {
        [Console]::Error.WriteLine("unexpected argument: $argument")
        print_usage
        exit 64
    }
    $BUILD_DIRECTORY = $argument
    $index += 1
}
$BUILD_DIRECTORY = (Resolve-Path $BUILD_DIRECTORY).Path

# NETCOM_STUB
Write-Output "skipped  ledger_faults (the script is not written yet, build $BUILD_DIRECTORY)"
Write-Output "options  relay_profile=$RELAY_PROFILE seed=$SEED"
exit 0

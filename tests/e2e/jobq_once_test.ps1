#
# jobq_once_test.ps1
#
# Chaos test of the job broker with real processes on 127.0.0.1: every job is done once or dead-lettered with a report.
#
# The PowerShell twin of tests/e2e/jobq_once_test.sh for Windows, with the same options and the same output lines.
# It runs a broker pair with journals, workers and a client, and while the client submits it kills workers at
# random, restarts the broker, fails the pair over and, with --relay, puts tools/hostile_relay.py with the profile
# between the client and the brokers. It samples the resident memory of every process once a second.
# It prints the invariant lines "invariant,jobq,done once,...", "invariant,jobq,none lost,..." and
# "invariant,jobq,memory flat,..." in the words of the .ps1 twin; the exit code is 1 when one failed.
# Until lecture L082 writes it, the script checks its command line and prints a skipped line (NETCOM_STUB).
# It needs PowerShell 7 (pwsh), the Windows PowerShell 5.1 of the system is too old.
#
# usage: tests/e2e/jobq_once_test.ps1 [build directory] [--jobs N] [--kill-workers N] [--failover N] [--relay PROFILE] [--seed N] [--restart-broker]
#

#Requires -Version 7.0

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

# settings with overridable defaults
$SOURCE_DIRECTORY = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$BUILD_DIRECTORY = if ($env:BUILD_DIRECTORY) { $env:BUILD_DIRECTORY } else { Join-Path $SOURCE_DIRECTORY 'build' }
$JOB_COUNT = '200'
$KILL_WORKER_COUNT = '2'
$FAILOVER_COUNT = '0'
$RELAY_PROFILE = ''
$SEED = '1'
$RESTART_BROKER = 'false'

# print the usage text
function print_usage {
    Write-Output 'tests/e2e/jobq_once_test.ps1 [build directory] [--jobs N] [--kill-workers N] [--failover N] [--relay PROFILE] [--seed N] [--restart-broker]'
    Write-Output "  build directory  CMake build directory with the jobq programs (default $BUILD_DIRECTORY)"
    Write-Output '  --jobs N         jobs that the client submits (default 200)'
    Write-Output '  --kill-workers N workers killed at random during the run (default 2)'
    Write-Output '  --failover N     failovers of the broker pair during the run (default 0)'
    Write-Output '  --relay PROFILE  profile of tools/hostile_relay.py between client and brokers, none by default'
    Write-Output '  --seed N         seed of the client, the kills and the relay (default 1)'
    Write-Output '  --restart-broker kill and restart the active broker once during the run'
}

# parse the arguments
$index = 0
while ($index -lt $args.Count) {
    $argument = [string]$args[$index]
    switch -CaseSensitive ($argument) {
        '--jobs' {
            if ($index + 1 -ge $args.Count) {
                [Console]::Error.WriteLine('--jobs needs a value')
                print_usage
                exit 64
            }
            $JOB_COUNT = [string]$args[$index + 1]
            $index += 2
        }
        '--kill-workers' {
            if ($index + 1 -ge $args.Count) {
                [Console]::Error.WriteLine('--kill-workers needs a value')
                print_usage
                exit 64
            }
            $KILL_WORKER_COUNT = [string]$args[$index + 1]
            $index += 2
        }
        '--failover' {
            if ($index + 1 -ge $args.Count) {
                [Console]::Error.WriteLine('--failover needs a value')
                print_usage
                exit 64
            }
            $FAILOVER_COUNT = [string]$args[$index + 1]
            $index += 2
        }
        '--relay' {
            if ($index + 1 -ge $args.Count) {
                [Console]::Error.WriteLine('--relay needs a value')
                print_usage
                exit 64
            }
            $RELAY_PROFILE = [string]$args[$index + 1]
            $index += 2
        }
        '--seed' {
            if ($index + 1 -ge $args.Count) {
                [Console]::Error.WriteLine('--seed needs a value')
                print_usage
                exit 64
            }
            $SEED = [string]$args[$index + 1]
            $index += 2
        }
        '--restart-broker' {
            $RESTART_BROKER = 'true'
            $index += 1
        }
        '--help' {
            print_usage
            exit 0
        }
        default {
            if ($argument.StartsWith('-')) {
                [Console]::Error.WriteLine("unknown option: $argument")
                print_usage
                exit 64
            }
            $BUILD_DIRECTORY = $argument
            $index += 1
        }
    }
}

# the values must be valid
if ($JOB_COUNT -notmatch '^[0-9]+$') {
    [Console]::Error.WriteLine("--jobs needs a number, got: $JOB_COUNT")
    exit 64
}
if ($KILL_WORKER_COUNT -notmatch '^[0-9]+$') {
    [Console]::Error.WriteLine("--kill-workers needs a number, got: $KILL_WORKER_COUNT")
    exit 64
}
if ($FAILOVER_COUNT -notmatch '^[0-9]+$') {
    [Console]::Error.WriteLine("--failover needs a number, got: $FAILOVER_COUNT")
    exit 64
}
if ($RELAY_PROFILE -ne '' -and $RELAY_PROFILE -cnotin @('clean', 'lan', 'wan', 'slow', 'flaky', 'blackhole', 'partition', 'stall', 'corrupt')) {
    [Console]::Error.WriteLine("--relay must be one of clean, lan, wan, slow, flaky, blackhole, partition, stall, corrupt, got: $RELAY_PROFILE")
    exit 64
}
if ($SEED -notmatch '^[0-9]+$') {
    [Console]::Error.WriteLine("--seed needs a number, got: $SEED")
    exit 64
}
if (-not (Test-Path -PathType Container $BUILD_DIRECTORY)) {
    [Console]::Error.WriteLine("$BUILD_DIRECTORY is not a directory")
    exit 66
}
$BUILD_DIRECTORY = (Resolve-Path $BUILD_DIRECTORY).Path

# NETCOM_STUB: the run is written with lecture L082
Write-Output "skipped  jobq_once jobs=$JOB_COUNT kill-workers=$KILL_WORKER_COUNT failover=$FAILOVER_COUNT relay=$RELAY_PROFILE seed=$SEED restart-broker=$RESTART_BROKER in $BUILD_DIRECTORY (NETCOM_STUB: not written yet)"
exit 0

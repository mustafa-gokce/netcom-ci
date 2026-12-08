#
# jobq_failover_test.ps1
#
# Failover test of the Binary Star pair with real processes on 127.0.0.1: every queued job completes after the failover.
#
# The PowerShell twin of tests/e2e/jobq_failover_test.sh for Windows, with the same options and the same output lines.
# It starts a primary and a backup broker, workers that know both, and a client with both endpoints,
# stops the primary while jobs are queued and waits until the backup is ACTIVE and the client is done.
# It counts the jobs that were unfinished at the kill and the jobs completed after it and prints
# "jobs queued at the failover: N; completed after: N" and "invariant,jobq,failover completed,ok|FAILED,DETAIL".
# The exit code is 1 when the two counts differ or a job ended without a result.
# Until lecture L081 writes it, the script checks its command line and prints a skipped line (NETCOM_STUB).
# It needs PowerShell 7 (pwsh), the Windows PowerShell 5.1 of the system is too old.
#
# usage: tests/e2e/jobq_failover_test.ps1 [build directory] [--jobs N] [--seed N]
#

#Requires -Version 7.0

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

# settings with overridable defaults
$SOURCE_DIRECTORY = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$BUILD_DIRECTORY = if ($env:BUILD_DIRECTORY) { $env:BUILD_DIRECTORY } else { Join-Path $SOURCE_DIRECTORY 'build' }
$JOB_COUNT = '100'
$SEED = '1'

# print the usage text
function print_usage {
    Write-Output 'tests/e2e/jobq_failover_test.ps1 [build directory] [--jobs N] [--seed N]'
    Write-Output "  build directory  CMake build directory with the jobq programs (default $BUILD_DIRECTORY)"
    Write-Output '  --jobs N         jobs that the client submits (default 100)'
    Write-Output '  --seed N         seed of the client and the kill time (default 1)'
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
        '--seed' {
            if ($index + 1 -ge $args.Count) {
                [Console]::Error.WriteLine('--seed needs a value')
                print_usage
                exit 64
            }
            $SEED = [string]$args[$index + 1]
            $index += 2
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
if ($SEED -notmatch '^[0-9]+$') {
    [Console]::Error.WriteLine("--seed needs a number, got: $SEED")
    exit 64
}
if (-not (Test-Path -PathType Container $BUILD_DIRECTORY)) {
    [Console]::Error.WriteLine("$BUILD_DIRECTORY is not a directory")
    exit 66
}
$BUILD_DIRECTORY = (Resolve-Path $BUILD_DIRECTORY).Path

# NETCOM_STUB: the run is written with lecture L081
Write-Output "skipped  jobq_failover jobs=$JOB_COUNT seed=$SEED in $BUILD_DIRECTORY (NETCOM_STUB: not written yet)"
exit 0

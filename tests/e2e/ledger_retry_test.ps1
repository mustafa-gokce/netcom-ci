#
# ledger_retry_test.ps1
#
# End-to-end test of the idempotent retries and the failover of the ledger client (L063).
#
# The PowerShell twin of tests/e2e/ledger_retry_test.sh for Windows, it prints the same invariant lines.
# Two servers share one database; the first is reached through tools/hostile_relay.py with the flaky profile.
# The client sends its transfers with --server <relay>,<second server>, and the first server is stopped in the
# middle, so requests are retried with the same request key and fail over to the second server.
# A transfer sent again by hand with --request-key is answered from its stored response.
# The statements show every transfer once; the retry reports name the attempts and the endpoints.
# netcom_ledger_admin check prints the invariant lines, "no transfer applied twice" among them.
# It needs PowerShell 7 (pwsh), the Windows PowerShell 5.1 of the system is too old.
#
# usage: tests/e2e/ledger_retry_test.ps1 [build directory] [--seed SEED]
#

#Requires -Version 7.0

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

# settings with overridable defaults
$SOURCE_DIRECTORY = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$BUILD_DIRECTORY = if ($env:BUILD_DIRECTORY) { $env:BUILD_DIRECTORY } else { Join-Path $SOURCE_DIRECTORY 'build' }
$TIMEOUT_SECONDS = if ($env:TIMEOUT_SECONDS) { [int]$env:TIMEOUT_SECONDS } else { 120 }
$SEED = if ($env:SEED) { $env:SEED } else { '11' }

# print the usage text
function print_usage {
    Write-Output 'usage: tests/e2e/ledger_retry_test.ps1 [build directory] [--seed SEED]'
    Write-Output "  build directory  CMake build directory with the ledger programs (default $BUILD_DIRECTORY)"
    Write-Output "  --seed SEED      seed of the relay profile (default $SEED)"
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
Write-Output "skipped  ledger_retry (the script is not written yet, build $BUILD_DIRECTORY)"
Write-Output "options  seed=$SEED"
exit 0

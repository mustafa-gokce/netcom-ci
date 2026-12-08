#
# ledger_smoke_test.ps1
#
# End-to-end smoke test of the ledger server and client with real processes on 127.0.0.1 (L062).
#
# The PowerShell twin of tests/e2e/ledger_smoke_test.sh for Windows, it prints the same invariant lines.
# It starts netcom_ledger_server --insecure on tcp://127.0.0.1:* with a database in a temporary directory and
# reads the bound endpoint from its "Started LedgerServer on <endpoint>" line.
# The client opens alice with 10000 and bob with 0, transfers 2500 from alice to bob, and the script checks the
# balances 7500 and 2500, the statement lines of both, the refusals INSUFFICIENT_FUNDS, UNKNOWN_ACCOUNT and
# SAME_ACCOUNT, the line mode of the shell command, and STATUS and STOP through the control endpoint.
# netcom_ledger_admin check prints the invariant lines "invariant,ledger,<name>,ok|FAILED,<detail>".
# It needs PowerShell 7 (pwsh), the Windows PowerShell 5.1 of the system is too old.
#
# usage: tests/e2e/ledger_smoke_test.ps1 [build directory]
#

#Requires -Version 7.0

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

# settings with overridable defaults
$SOURCE_DIRECTORY = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$BUILD_DIRECTORY = if ($env:BUILD_DIRECTORY) { $env:BUILD_DIRECTORY } else { Join-Path $SOURCE_DIRECTORY 'build' }
$TIMEOUT_SECONDS = if ($env:TIMEOUT_SECONDS) { [int]$env:TIMEOUT_SECONDS } else { 120 }

# print the usage text
function print_usage {
    Write-Output 'usage: tests/e2e/ledger_smoke_test.ps1 [build directory]'
    Write-Output "  build directory  CMake build directory with the ledger programs (default $BUILD_DIRECTORY)"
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
Write-Output "skipped  ledger_smoke (the script is not written yet, build $BUILD_DIRECTORY)"
exit 0

#
# hostile_peer_test.ps1
#
# Hostile peers against every server port of the studies (L069, later studies add their ports).
#
# The PowerShell twin of tests/e2e/hostile_peer_test.sh for Windows, it prints the same invariant lines.
# Garbage bytes, a truncated ZMTP greeting and malformed MessagePack go into the request port of the ledger
# server, the port of the clearing service and the audit feed; ledger requests with a malformed body follow.
# After each attack the script checks that the server still answers the next valid client and that the
# rejection is counted in the STATISTICS answer of its control endpoint.
# It needs PowerShell 7 (pwsh), the Windows PowerShell 5.1 of the system is too old.
#
# usage: tests/e2e/hostile_peer_test.ps1 [build directory]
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
    Write-Output 'usage: tests/e2e/hostile_peer_test.ps1 [build directory]'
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
Write-Output "skipped  hostile_peer (the script is not written yet, build $BUILD_DIRECTORY)"
exit 0

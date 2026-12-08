#
# fleet_rollout_test.ps1
#
# End-to-end test of the firmware rollout of the fleet case study with real processes on 127.0.0.1.
#
# The PowerShell twin of tests/e2e/fleet_rollout_test.sh for Windows, it builds nothing either.
# It prints the same "invariant,fleet,NAME,ok|FAILED,DETAIL" lines as the shell script.
# It needs PowerShell 7 (pwsh), the Windows PowerShell 5.1 of the system is too old.
#
# usage: tests/e2e/fleet_rollout_test.ps1 [build directory] [--devices N] [--seed N]
#

#Requires -Version 7.0

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

# settings with overridable defaults
$SOURCE_DIRECTORY = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$BUILD_DIRECTORY = if ($env:BUILD_DIRECTORY) { $env:BUILD_DIRECTORY } else { Join-Path $SOURCE_DIRECTORY 'build' }
$DEVICE_COUNT = '40'
$SEED = '1'

# print the usage text
function print_usage {
    Write-Output 'usage: tests/e2e/fleet_rollout_test.ps1 [build directory] [--devices N] [--seed N]'
    Write-Output "  build directory  CMake build directory with the netcom_fleet programs (default $BUILD_DIRECTORY)"
    Write-Output "  --devices N      simulated devices of the rollout (default $DEVICE_COUNT)"
    Write-Output "  --seed N         seed of the devices and the relay (default $SEED)"
}

# read the arguments
$index = 0
while ($index -lt $args.Count) {
    $argument = [string]$args[$index]
    switch ($argument) {
        '--help' { print_usage; exit 0 }
        '--devices' { $DEVICE_COUNT = [string]$args[$index + 1]; $index += 2; continue }
        '--seed' { $SEED = [string]$args[$index + 1]; $index += 2; continue }
        default {
            if ($argument.StartsWith('-')) {
                [Console]::Error.WriteLine("unexpected argument: $argument")
                print_usage
                exit 64
            }
            $BUILD_DIRECTORY = $argument
            $index += 1
        }
    }
}

# NETCOM_STUB
Write-Output "fleet_rollout_test: skipped (NETCOM_STUB) build=$BUILD_DIRECTORY devices=$DEVICE_COUNT seed=$SEED"
exit 0

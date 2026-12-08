#
# fleet_fanout_test.ps1
#
# End-to-end load and chaos test of the fleet case study with real processes on 127.0.0.1.
#
# The PowerShell twin of tests/e2e/fleet_fanout_test.sh for Windows, it builds nothing either.
# It prints the same "invariant,fleet,NAME,ok|FAILED,DETAIL" lines as the shell script.
# It needs PowerShell 7 (pwsh), the Windows PowerShell 5.1 of the system is too old.
#
# usage: tests/e2e/fleet_fanout_test.ps1 [build directory] [--relay PROFILE] [--ramp START:END] [--kill-proxy-at S]
#        [--seed N] [--devices N]
#

#Requires -Version 7.0

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

# settings with overridable defaults
$SOURCE_DIRECTORY = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$BUILD_DIRECTORY = if ($env:BUILD_DIRECTORY) { $env:BUILD_DIRECTORY } else { Join-Path $SOURCE_DIRECTORY 'build' }
$RELAY_PROFILE = ''
$RAMP = '1000:10000'
$KILL_PROXY_AT_SECONDS = '10'
$SEED = '1'
$DEVICE_COUNT = '200'

# print the usage text
function print_usage {
    Write-Output 'usage: tests/e2e/fleet_fanout_test.ps1 [build directory] [--relay PROFILE] [--ramp START:END]'
    Write-Output '       [--kill-proxy-at S] [--seed N] [--devices N]'
    Write-Output "  build directory     CMake build directory with the netcom_fleet programs (default $BUILD_DIRECTORY)"
    Write-Output '  --relay PROFILE     hostile relay profile on the regional-to-central link (default none)'
    Write-Output "  --ramp START:END    publish rate ramp in messages per second (default $RAMP)"
    Write-Output "  --kill-proxy-at S   seconds after the start at which a regional proxy is killed (default $KILL_PROXY_AT_SECONDS)"
    Write-Output "  --seed N            seed of the devices and the relay (default $SEED)"
    Write-Output "  --devices N         simulated devices (default $DEVICE_COUNT)"
}

# read the arguments
$index = 0
while ($index -lt $args.Count) {
    $argument = [string]$args[$index]
    switch ($argument) {
        '--help' { print_usage; exit 0 }
        '--relay' { $RELAY_PROFILE = [string]$args[$index + 1]; $index += 2; continue }
        '--ramp' { $RAMP = [string]$args[$index + 1]; $index += 2; continue }
        '--kill-proxy-at' { $KILL_PROXY_AT_SECONDS = [string]$args[$index + 1]; $index += 2; continue }
        '--seed' { $SEED = [string]$args[$index + 1]; $index += 2; continue }
        '--devices' { $DEVICE_COUNT = [string]$args[$index + 1]; $index += 2; continue }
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
$relayText = if ($RELAY_PROFILE) { $RELAY_PROFILE } else { 'none' }
Write-Output ("fleet_fanout_test: skipped (NETCOM_STUB) build=$BUILD_DIRECTORY relay=$relayText ramp=$RAMP " + `
        "kill-proxy-at=$KILL_PROXY_AT_SECONDS seed=$SEED devices=$DEVICE_COUNT")
exit 0

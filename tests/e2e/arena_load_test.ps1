#
# arena_load_test.ps1
#
# Load day of the arena with real processes on 127.0.0.1: a lobby, two room nodes and processes of bots.
#
# The PowerShell twin of tests/e2e/arena_load_test.sh for Windows, it builds nothing either and checks the same
# invariants: the tick p99 of every node within --budget-ms, every player of the killed room node 2 re-placed by the
# lobby, and no bot given up that the lobby could have placed.
# Windows has no ulimit, the script prints the socket limit of the bots instead; the smoke size of Windows is 50 bots
# at most, a larger --bots is cut to 50 with a line that says so.
# With --relay PROFILE a quarter of the bots joins room node 1 directly through tools/hostile_relay.py with that profile.
# The script is the load driver of tools/run_load_test.ps1 arena as well, with the sizes smoke, full and soak of the
# shell script; an explicit option overrides the value of the size.
# Every case runs before the exit code is set, 0 means that every invariant held.
# It needs PowerShell 7 (pwsh), the Windows PowerShell 5.1 of the system is too old.
#
# usage: tests/e2e/arena_load_test.ps1 [build directory] [--size SIZE] [--bots N] [--rooms N] [--seconds N]
#        [--budget-ms N] [--seed N] [--processes N] [--relay PROFILE]
#

#Requires -Version 7.0

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

# settings with overridable defaults
$SOURCE_DIRECTORY = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$BUILD_DIRECTORY = if ($env:BUILD_DIRECTORY) { $env:BUILD_DIRECTORY } else { Join-Path $SOURCE_DIRECTORY 'build' }
$TIMEOUT_SECONDS = if ($env:TIMEOUT_SECONDS) { [int]$env:TIMEOUT_SECONDS } else { 120 }
$EXECUTABLE_SUFFIX = if ($IsWindows) { '.exe' } else { '' }
$WINDOWS_BOT_LIMIT = 50
$SIZES = @{
    'smoke' = @{ '--bots' = '32'; '--rooms' = '4'; '--seconds' = '12'; '--processes' = '2' }
    'full' = @{ '--bots' = '1000'; '--rooms' = '16'; '--seconds' = '60'; '--processes' = '4' }
    'soak' = @{ '--bots' = '200'; '--rooms' = '4'; '--seconds' = '1800'; '--processes' = '2' }
}
$values = @{
    '--bots' = ''
    '--rooms' = ''
    '--seconds' = ''
    '--budget-ms' = '8'
    '--seed' = '1'
    '--processes' = ''
}
$SIZE = 'smoke'
$RELAY_PROFILE = ''

# print the usage text
function print_usage {
    Write-Output 'usage: tests/e2e/arena_load_test.ps1 [build directory] [--size SIZE] [--bots N] [--rooms N] [--seconds N]'
    Write-Output '       [--budget-ms N] [--seed N] [--processes N] [--relay PROFILE]'
    Write-Output "  build directory  CMake build directory with the arena programs (default $BUILD_DIRECTORY)"
    Write-Output "  --size SIZE      smoke (32 bots, 4 rooms, 12 s), full (1000, 16, 60 s) or soak (200, 4, 1800 s) (default $SIZE)"
    Write-Output "  --bots N         bots of the run, at most $WINDOWS_BOT_LIMIT on Windows (default of the size)"
    Write-Output '  --rooms N        rooms that the lobby fills with the bots (default of the size)'
    Write-Output '  --seconds N      length of the run, room node 2 is killed halfway (default of the size)'
    Write-Output "  --budget-ms N    tick budget, a tick p99 above it fails the run (default $($values['--budget-ms']))"
    Write-Output "  --seed N         seed of the rooms and the bots (default $($values['--seed']))"
    Write-Output '  --processes N    netcom_arena_bots processes that share the bots (default of the size)'
    Write-Output '  --relay PROFILE  profile of tools/hostile_relay.py for a quarter of the bots, such as wan (default none)'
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
    if ($values.ContainsKey($argument) -or $argument -eq '--relay' -or $argument -eq '--size') {
        if ($index + 1 -ge $args.Count) {
            [Console]::Error.WriteLine("$argument needs a value")
            print_usage
            exit 64
        }
        $value = [string]$args[$index + 1]
        if ($argument -eq '--relay') {
            $RELAY_PROFILE = $value
        } elseif ($argument -eq '--size') {
            $SIZE = $value
        } elseif ($value -notmatch '^[0-9]+$') {
            [Console]::Error.WriteLine("$argument needs a number, got: $value")
            exit 64
        } else {
            $values[$argument] = $value
        }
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

if (-not $SIZES.ContainsKey($SIZE)) {
    [Console]::Error.WriteLine("unknown size: '$SIZE', expected smoke, full or soak")
    print_usage
    exit 64
}
foreach ($name in @($SIZES[$SIZE].Keys)) {
    if ($values[$name] -eq '') {
        $values[$name] = $SIZES[$SIZE][$name]
    }
}

# NETCOM_STUB
[Console]::Error.WriteLine('arena_load_test.ps1 is not implemented yet')
exit 1

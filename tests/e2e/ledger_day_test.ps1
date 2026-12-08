#
# ledger_day_test.ps1
#
# Fault day of the ledger: clients, transfers, hard kills, backup, restore and replay (L070).
#
# The PowerShell twin of tests/e2e/ledger_day_test.sh for Windows, it prints the same invariant lines.
# Two shards, the clearing service and the audit follower run; the clients open accounts and send transfers,
# cross-shard ones among them. The kill schedule of the seed kills servers and the clearing service with
# kill -9 (Stop-Process on Windows) and starts them again; a backup is taken while the transfers run.
# At the end the backup is restored to a second file with --replay of the audit store, as on a new host.
# The four invariant lines are identical in the .ps1 twin: "money conserved", "no transfer applied twice",
# "audit chain valid" and "no saga left open".
# It needs PowerShell 7 (pwsh), the Windows PowerShell 5.1 of the system is too old.
#
# usage: tests/e2e/ledger_day_test.ps1 [build directory] [--clients COUNT] [--transfers COUNT] [--kills COUNT] [--seed SEED] [--relay PROFILE]
#

#Requires -Version 7.0

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

# settings with overridable defaults
$SOURCE_DIRECTORY = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$BUILD_DIRECTORY = if ($env:BUILD_DIRECTORY) { $env:BUILD_DIRECTORY } else { Join-Path $SOURCE_DIRECTORY 'build' }
$TIMEOUT_SECONDS = if ($env:TIMEOUT_SECONDS) { [int]$env:TIMEOUT_SECONDS } else { 120 }
$CLIENT_COUNT = if ($env:CLIENT_COUNT) { $env:CLIENT_COUNT } else { '4' }
$TRANSFER_COUNT = if ($env:TRANSFER_COUNT) { $env:TRANSFER_COUNT } else { '200' }
$KILL_COUNT = if ($env:KILL_COUNT) { $env:KILL_COUNT } else { '2' }
$SEED = if ($env:SEED) { $env:SEED } else { '42' }
$RELAY_PROFILE = if ($env:RELAY_PROFILE) { $env:RELAY_PROFILE } else { 'clean' }

# print the usage text
function print_usage {
    Write-Output 'usage: tests/e2e/ledger_day_test.ps1 [build directory] [--clients COUNT] [--transfers COUNT] [--kills COUNT] [--seed SEED] [--relay PROFILE]'
    Write-Output "  build directory  CMake build directory with the ledger programs (default $BUILD_DIRECTORY)"
    Write-Output "  --clients COUNT  client processes (default $CLIENT_COUNT)"
    Write-Output "  --transfers COUNT transfers of all clients together (default $TRANSFER_COUNT)"
    Write-Output "  --kills COUNT    hard kills of the schedule (default $KILL_COUNT)"
    Write-Output "  --seed SEED      seed of the accounts, amounts and kill schedule (default $SEED)"
    Write-Output "  --relay PROFILE  profile of tools/hostile_relay.py between clients and servers (default $RELAY_PROFILE)"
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
    if ($argument -eq '--clients' -and $index + 1 -lt $args.Count) {
        $CLIENT_COUNT = $args[$index + 1]
        $index += 2
        continue
    }
    if ($argument -eq '--transfers' -and $index + 1 -lt $args.Count) {
        $TRANSFER_COUNT = $args[$index + 1]
        $index += 2
        continue
    }
    if ($argument -eq '--kills' -and $index + 1 -lt $args.Count) {
        $KILL_COUNT = $args[$index + 1]
        $index += 2
        continue
    }
    if ($argument -eq '--seed' -and $index + 1 -lt $args.Count) {
        $SEED = $args[$index + 1]
        $index += 2
        continue
    }
    if ($argument -eq '--relay' -and $index + 1 -lt $args.Count) {
        $RELAY_PROFILE = $args[$index + 1]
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
Write-Output "skipped  ledger_day (the script is not written yet, build $BUILD_DIRECTORY)"
Write-Output "options  client_count=$CLIENT_COUNT transfer_count=$TRANSFER_COUNT kill_count=$KILL_COUNT seed=$SEED relay_profile=$RELAY_PROFILE"
exit 0

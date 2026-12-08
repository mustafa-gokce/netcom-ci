#
# jobq_load_test.ps1
#
# Load driver of the job broker for tools/run_load_test.sh, with real processes on 127.0.0.1.
#
# The PowerShell twin of tests/e2e/jobq_load_test.sh for Windows, with the same options and the same output lines.
# It runs a broker, workers and clients at the size and prints the lines that tools/load_report.py reads:
# "measured,jobq,strategy=S;workers=W;skew=K,throughput|wait_p50|wait_p99,VALUE,UNIT" per case, the invariant
# "invariant,jobq,jobs done,ok|FAILED,DETAIL", and with --large-result the resident memory of the client and the worker,
# sampled once a second by the script from /proc/<pid>/status ("measured,jobq,process=client,rss_peak,VALUE,KiB").
# The soak size also prints "invariant,jobq,memory flat,ok|FAILED,DETAIL" from those samples.
# tools/run_load_test.sh jobq runs this script in place of a load program and passes its options on.
# Until lecture L078 writes it, the script checks its command line and prints a skipped line (NETCOM_STUB).
# It needs PowerShell 7 (pwsh), the Windows PowerShell 5.1 of the system is too old.
#
# usage: tests/e2e/jobq_load_test.ps1 [build directory] [--size SIZE] [--seed N] [--strategy STRATEGY] [--workers LIST] [--skew N] [--large-result SIZE]
#

#Requires -Version 7.0

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

# settings with overridable defaults
$SOURCE_DIRECTORY = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$BUILD_DIRECTORY = if ($env:BUILD_DIRECTORY) { $env:BUILD_DIRECTORY } else { Join-Path $SOURCE_DIRECTORY 'build' }
$SIZE = 'smoke'
$SEED = '1'
$STRATEGY = 'LEAST_RECENTLY_USED'
$WORKER_COUNTS = '4'
$SKEW = '1'
$LARGE_RESULT = ''

# print the usage text
function print_usage {
    Write-Output 'tests/e2e/jobq_load_test.ps1 [build directory] [--size SIZE] [--seed N] [--strategy STRATEGY] [--workers LIST] [--skew N] [--large-result SIZE]'
    Write-Output "  build directory  CMake build directory with the jobq programs (default $BUILD_DIRECTORY)"
    Write-Output '  --size SIZE      size of the run: smoke, full or soak (default smoke)'
    Write-Output '  --seed N         seed of the clients and the selection (default 1)'
    Write-Output '  --strategy STRATEGYworker selection, or all for every strategy (default LEAST_RECENTLY_USED)'
    Write-Output '  --workers LIST   worker counts, comma-separated (default 4)'
    Write-Output '  --skew N         busy time of a slow job as a multiple of a normal one (default 1)'
    Write-Output '  --large-result SIZEsize of a render result with K, M or G, none by default'
}

# parse the arguments
$index = 0
while ($index -lt $args.Count) {
    $argument = [string]$args[$index]
    switch -CaseSensitive ($argument) {
        '--size' {
            if ($index + 1 -ge $args.Count) {
                [Console]::Error.WriteLine('--size needs a value')
                print_usage
                exit 64
            }
            $SIZE = [string]$args[$index + 1]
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
        '--strategy' {
            if ($index + 1 -ge $args.Count) {
                [Console]::Error.WriteLine('--strategy needs a value')
                print_usage
                exit 64
            }
            $STRATEGY = [string]$args[$index + 1]
            $index += 2
        }
        '--workers' {
            if ($index + 1 -ge $args.Count) {
                [Console]::Error.WriteLine('--workers needs a value')
                print_usage
                exit 64
            }
            $WORKER_COUNTS = [string]$args[$index + 1]
            $index += 2
        }
        '--skew' {
            if ($index + 1 -ge $args.Count) {
                [Console]::Error.WriteLine('--skew needs a value')
                print_usage
                exit 64
            }
            $SKEW = [string]$args[$index + 1]
            $index += 2
        }
        '--large-result' {
            if ($index + 1 -ge $args.Count) {
                [Console]::Error.WriteLine('--large-result needs a value')
                print_usage
                exit 64
            }
            $LARGE_RESULT = [string]$args[$index + 1]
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
if ($SIZE -cnotin @('smoke', 'full', 'soak')) {
    [Console]::Error.WriteLine("--size must be one of smoke, full, soak, got: $SIZE")
    exit 64
}
if ($SEED -notmatch '^[0-9]+$') {
    [Console]::Error.WriteLine("--seed needs a number, got: $SEED")
    exit 64
}
if ($STRATEGY -cnotin @('ROUND_ROBIN', 'LEAST_RECENTLY_USED', 'LEAST_LOADED', 'POWER_OF_TWO_CHOICES', 'STICKY_KEY', 'all')) {
    [Console]::Error.WriteLine("--strategy must be one of ROUND_ROBIN, LEAST_RECENTLY_USED, LEAST_LOADED, POWER_OF_TWO_CHOICES, STICKY_KEY, all, got: $STRATEGY")
    exit 64
}
if ($WORKER_COUNTS -notmatch '^[0-9]+(,[0-9]+)*$') {
    [Console]::Error.WriteLine("--workers needs numbers separated by commas, got: $WORKER_COUNTS")
    exit 64
}
if ($SKEW -notmatch '^[0-9]+$') {
    [Console]::Error.WriteLine("--skew needs a number, got: $SKEW")
    exit 64
}
if ($LARGE_RESULT -ne '' -and $LARGE_RESULT -cnotmatch '^[0-9]+[KMG]?$') {
    [Console]::Error.WriteLine("--large-result needs a size such as 200M, got: $LARGE_RESULT")
    exit 64
}
if (-not (Test-Path -PathType Container $BUILD_DIRECTORY)) {
    [Console]::Error.WriteLine("$BUILD_DIRECTORY is not a directory")
    exit 66
}
$BUILD_DIRECTORY = (Resolve-Path $BUILD_DIRECTORY).Path

# NETCOM_STUB: the run is written with lecture L078
Write-Output "skipped  jobq_load size=$SIZE seed=$SEED strategy=$STRATEGY workers=$WORKER_COUNTS skew=$SKEW large-result=$LARGE_RESULT in $BUILD_DIRECTORY (NETCOM_STUB: not written yet)"
exit 0

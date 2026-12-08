#
# deploy_keys.ps1
#
# Install the key files of a netcom service from a source directory into its key directory with owner-only permissions.
#
# The PowerShell twin of tools/deploy_keys.sh. On Windows icacls removes the inherited rights of the key directory and of
# every secret key and ticket key file and grants full control to the user that runs the script only; on Linux and
# macOS it sets 700 and 600 like the shell script. Public key files (NAME.key) stay readable. An existing file is
# replaced only with --replace, the old secret key is kept as NAME.key_secret.previous until the rotation is over.
# The script prints one line per installed file and never prints a key.
# It needs PowerShell 7 (pwsh), the Windows PowerShell 5.1 of the system is too old.
#
# usage: tools/deploy_keys.ps1 SOURCE_DIRECTORY KEY_DIRECTORY [--name NAME ...] [--ticket-key FILE] [--replace]
#

#Requires -Version 7.0

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

# print the usage text
function print_usage {
    Write-Output 'usage: tools/deploy_keys.ps1 SOURCE_DIRECTORY KEY_DIRECTORY [--name NAME ...] [--ticket-key FILE] [--replace]'
    Write-Output '  SOURCE_DIRECTORY  directory with the generated key files, such as the output of netcom_cli keygen'
    Write-Output '  KEY_DIRECTORY     key directory of the service, created owner-only when it does not exist'
    Write-Output '  --name NAME       key pair to install, such as arena_room, repeatable (default every pair of the source)'
    Write-Output '  --ticket-key FILE ticket key file to install owner-only as well'
    Write-Output '  --replace         replace existing files and keep the old secret key as NAME.key_secret.previous'
}

# parse the arguments
$sourceKeyDirectory = ''
$targetKeyDirectory = ''
$names = @()
$ticketKeyFile = ''
$replace = $false
$index = 0
while ($index -lt $args.Count) {
    $argument = [string]$args[$index]
    if ($argument -eq '--help') {
        print_usage
        exit 0
    }
    if ($argument -eq '--name' -or $argument -eq '--ticket-key') {
        if ($index + 1 -ge $args.Count) {
            [Console]::Error.WriteLine("$argument needs a value")
            print_usage
            exit 64
        }
        if ($argument -eq '--name') { $names += [string]$args[$index + 1] } else { $ticketKeyFile = [string]$args[$index + 1] }
        $index += 2
        continue
    }
    if ($argument -eq '--replace') {
        $replace = $true
        $index += 1
        continue
    }
    if ($argument.StartsWith('-')) {
        [Console]::Error.WriteLine("unknown option: $argument")
        print_usage
        exit 64
    }
    if ($sourceKeyDirectory -eq '') {
        $sourceKeyDirectory = $argument
    } elseif ($targetKeyDirectory -eq '') {
        $targetKeyDirectory = $argument
    } else {
        [Console]::Error.WriteLine("unexpected argument: $argument")
        print_usage
        exit 64
    }
    $index += 1
}
if ($sourceKeyDirectory -eq '' -or $targetKeyDirectory -eq '') {
    [Console]::Error.WriteLine('SOURCE_DIRECTORY and KEY_DIRECTORY are needed')
    print_usage
    exit 64
}

# NETCOM_STUB
[Console]::Error.WriteLine("deploy_keys.ps1 is not implemented yet (names: $($names.Count), replace: $replace, ticket key: $($ticketKeyFile -ne ''))")
exit 1

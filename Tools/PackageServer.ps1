# Packages the dedicated server with the source engine, then packs the .tar.gz the developer portal takes.
#   .\Tools\PackageServer.ps1                    -> Packaged\Development\LinuxServer + LinuxServer.tar.gz
#   .\Tools\PackageServer.ps1 -Platform Win64    -> Packaged\Development\WindowsServer (local testing)
#   .\Tools\PackageServer.ps1 -Configuration Shipping -> Packaged\Shipping\LinuxServer + LinuxServer.tar.gz
param([ValidateSet('Linux', 'Win64')] [string]$Platform = 'Linux', [ValidateSet('DebugGame', 'Development', 'Shipping')] [string]$Configuration = 'Development')
. "$PSScriptRoot\Env.ps1"
if ($Platform -eq 'Linux' -and -not $env:LINUX_MULTIARCH_ROOT) {
	$env:LINUX_MULTIARCH_ROOT = [Environment]::GetEnvironmentVariable('LINUX_MULTIARCH_ROOT', 'Machine')
}
# One folder per configuration, so a build never picks up another configuration's binaries and symbols.
$out = Join-Path $Root "Packaged\$Configuration"
& "$Source\Engine\Build\BatchFiles\RunUAT.bat" BuildCookRun "-project=$UProject" -unattended -utf8output -nop4 -build -cook -stage -pak -archive "-archivedirectory=$out" -server -noclient "-serverplatform=$Platform" "-serverconfig=$Configuration"
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
$folder = if ($Platform -eq 'Linux') { 'LinuxServer' } else { 'WindowsServer' }
# Windows' own tar (Git's would read "D:\..." as a remote host). Debug symbols are left out.
& "$env:SystemRoot\System32\tar.exe" -czf "$out\$folder.tar.gz" --exclude=*.pdb --exclude=*.debug --exclude=*.sym --exclude=Saved -C "$out\$folder" .
Get-Item "$out\$folder.tar.gz" | ForEach-Object { '{0} ({1:N0} MB)' -f $_.FullName, ($_.Length / 1MB) }

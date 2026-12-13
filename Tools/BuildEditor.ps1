# Builds the editor module.  -FromSource builds it for the source engine (needed before cooking with it).
param([switch]$FromSource)
. "$PSScriptRoot\Env.ps1"
$engine = if ($FromSource) { $Source } else { $Editor }
& "$engine\Engine\Build\BatchFiles\Build.bat" "${Name}Editor" Win64 Development "-project=$UProject" -WaitMutex

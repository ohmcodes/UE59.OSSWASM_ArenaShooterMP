# Builds the OnlineSubsystemWASM plugin for the editor (gameplay is Blueprint; the game module is an empty default).  -FromSource builds it for the source engine (needed before cooking with it).
param([switch]$FromSource)
. "$PSScriptRoot\Env.ps1"
$engine = if ($FromSource) { $Source } else { $Editor }
& "$engine\Engine\Build\BatchFiles\Build.bat" "${Name}Editor" Win64 Development "-project=$UProject" -WaitMutex

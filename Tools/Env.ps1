# Shared paths. The source engine is needed for the dedicated server, and server and clients must come from the same engine.
$Root = Split-Path -Parent $PSScriptRoot
$Name = 'OSSW_ArenaShooter'
$UProject = Join-Path $Root "$Name.uproject"
$Editor = if ($env:UE_EDITOR_ENGINE) { $env:UE_EDITOR_ENGINE } else { 'D:\UE5 Engines\UE_5.9' }
$Source = if ($env:UE_SOURCE_ENGINE) { $env:UE_SOURCE_ENGINE } else { 'D:\UE5 Source\UE59_SRC' }

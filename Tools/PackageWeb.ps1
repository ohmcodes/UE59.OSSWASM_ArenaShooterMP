# Packages the web (Wasm) client with the source engine -> Packaged\Web. Needs WASM_EMSDK_ROOT (emsdk 6.0.10).
# Use Shipping for anything public; Development keeps the console for testing.
param([string]$Configuration = 'Shipping')
. "$PSScriptRoot\Env.ps1"
if (-not $env:WASM_EMSDK_ROOT) { $env:WASM_EMSDK_ROOT = [Environment]::GetEnvironmentVariable('WASM_EMSDK_ROOT', 'User') }
$out = Join-Path $Root 'Packaged\Web'
& "$Source\Engine\Build\BatchFiles\RunUAT.bat" BuildCookRun "-project=$UProject" -unattended -utf8output -nop4 -build -cook -stage -pak -iostore -package -archive "-archivedirectory=$out" -platform=Wasm "-clientconfig=$Configuration" "-AdditionalCookerOptions=-unattended -nopause -nosplash -nullrhi"
exit $LASTEXITCODE

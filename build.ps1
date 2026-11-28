# Builds Wanderer (Release: VST3, standalone, the test program). build.cmd is started by the folder's short (ASCII)
# name and maps the drive letter X:. Usage: powershell -File build.ps1 [target], e.g. build.ps1 WandererTest
param([string] $Target = "")
$here = $PSScriptRoot
$env:OVK_LIBS = (Resolve-Path (Join-Path $here "..\..\Libraries")).Path
$short = (New-Object -ComObject Scripting.FileSystemObject).GetFolder($here).ShortPath
cmd /c "$short\build.cmd $Target"
exit $LASTEXITCODE

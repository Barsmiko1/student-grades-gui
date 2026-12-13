# Builds the program and the installer (output\StudentGradesSetup.msi).
# Needs Windows with Visual Studio 2022 ("Desktop development with C++"
# and "C++/CLI support") and the .NET SDK (for the WiX installer project).
# Run it in PowerShell from this folder:  .\build-installer.ps1

$ErrorActionPreference = "Stop"

$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
$vsFolder = & $vswhere -latest -products * -requires Microsoft.Component.MSBuild -property installationPath
$msbuild = & $vswhere -latest -products * -requires Microsoft.Component.MSBuild -find "MSBuild\**\Bin\MSBuild.exe" | Select-Object -First 1
Write-Host "Visual Studio: $vsFolder"
Write-Host "MSBuild: $msbuild"

& $msbuild StudentGradesGui.sln /p:Configuration=Release /p:Platform=x64 /m
if ($LASTEXITCODE -ne 0) {
    throw "Building the program failed"
}

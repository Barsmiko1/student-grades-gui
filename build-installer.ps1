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

# The files are in Visual Studio: VC\Redist\MSVC\<version>\x64\Microsoft.VC143.CRT
$crtFolder = Get-ChildItem "$vsFolder\VC\Redist\MSVC" -Recurse -Directory -Filter "Microsoft.VC*.CRT" |
    Where-Object { $_.Parent.Name -eq "x64" -and $_.FullName -notlike "*onecore*" } |
    Sort-Object FullName -Descending |
    Select-Object -First 1
Write-Host "Visual C++ runtime: $($crtFolder.FullName)"

New-Item -ItemType Directory -Force runtime | Out-Null
foreach ($dll in "msvcp140.dll", "vcruntime140.dll", "vcruntime140_1.dll") {
    Copy-Item (Join-Path $crtFolder.FullName $dll) runtime
}

dotnet build Installer\StudentGradesInstaller.wixproj -c Release
if ($LASTEXITCODE -ne 0) {
    throw "Building the installer failed"
}

New-Item -ItemType Directory -Force output | Out-Null
Get-ChildItem Installer\bin -Recurse -Filter StudentGradesSetup.msi | Copy-Item -Destination output
Get-ChildItem output

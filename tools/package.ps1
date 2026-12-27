# Builds deSPIRIA.exe and the release zip: dist\deSPIRIA-DreamRecomp-v<version>-windows-x64.zip
# <version> is launcher\release-version.txt. kit\kit-version.txt is separate: changing it makes every
# player rebuild the game (5-15 minutes), so only bump it when the built game changes.
# Releases are built by .github\workflows\release.yml. Needs llvm-mingw's clang and llvm-windres.
# Usage: powershell -File tools\package.ps1 [-Clang C:\llvm-mingw\bin\clang.exe]
param([string]$Clang = 'clang.exe')
$ErrorActionPreference = 'Stop'
$repo = Split-Path -Parent $PSScriptRoot
$kitVersion = (Get-Content -LiteralPath "$repo\kit\kit-version.txt" -Raw).Trim()
$version = (Get-Content -LiteralPath "$repo\launcher\release-version.txt" -Raw).Trim()
if ($version -notmatch '^(\d+)\.(\d+)\.(\d+)$') { throw "bad version in launcher\release-version.txt: $version" }
$major, $minor, $patch = $Matches[1], $Matches[2], $Matches[3]
$stage = "$repo\dist\stage"
$zip = "$repo\dist\deSPIRIA-DreamRecomp-v$version-windows-x64.zip"

if (Test-Path -LiteralPath $stage) { Remove-Item -LiteralPath $stage -Recurse -Force }
New-Item -ItemType Directory -Force -Path $stage | Out-Null
$res = "$repo\dist\despiria_launcher.res"
$windres = Join-Path (Split-Path -Parent (Get-Command $Clang).Source) 'llvm-windres.exe'
& $windres "-DREL_MAJOR=$major" "-DREL_MINOR=$minor" "-DREL_PATCH=$patch" "$repo\launcher\despiria_launcher.rc" -O coff -o $res
if ($LASTEXITCODE -ne 0) { throw 'launcher resources failed' }
# -s leaves out debug info; the source is public and the build is not packed.
# --stack: the path buffers on the stack are 64 KB each, so do not rely on the linker's default (1 MB in lld).
& $Clang -O2 -s -std=c11 -Wall -Wextra -municode -mwindows -static '-Wl,--stack,2097152' "-DKIT_VER=$kitVersion" `
    "$repo\launcher\despiria_launcher.c" $res -o "$stage\deSPIRIA.exe"
if ($LASTEXITCODE -ne 0) { throw 'launcher build failed' }

Copy-Item -LiteralPath "$repo\kit" -Destination "$stage\kit" -Recurse
Copy-Item -LiteralPath "$repo\README.md", "$repo\LICENSE" -Destination $stage

if (Test-Path -LiteralPath $zip) { Remove-Item -LiteralPath $zip }
Compress-Archive -Path "$stage\*" -DestinationPath $zip
Get-Item -LiteralPath $zip | Select-Object Name, Length

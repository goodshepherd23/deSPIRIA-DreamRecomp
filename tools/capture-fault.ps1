# Plays deSPIRIA and keeps every run's log, so a fault is never overwritten by the next run.
# game.log is rewritten on each launch; this archives it before and after play.
# Usage: powershell -NoProfile -ExecutionPolicy Bypass -File tools\capture-fault.ps1
#        [-Root <folder holding deSPIRIA.exe>] [-Out <folder for the kept logs>]
param(
    [string]$Root = (Split-Path -Parent $PSScriptRoot),
    [string]$Out  = "$env:LOCALAPPDATA\deSPIRIA-DreamRecomp\fault-logs"
)
$ErrorActionPreference = 'Stop'
$log = "$env:LOCALAPPDATA\deSPIRIA-DreamRecomp\game\game.log"
New-Item -ItemType Directory -Force -Path $Out | Out-Null

function Save-Log([string]$tag) {
    if (-not (Test-Path -LiteralPath $log)) { return $null }
    $name = "{0}-{1}.log" -f (Get-Date -Format 'yyyyMMdd-HHmmss'), $tag
    Copy-Item -LiteralPath $log -Destination "$Out\$name"
    return "$Out\$name"
}

$kept = Save-Log 'previous'
if ($kept) { Write-Host "kept the existing log as $kept" }

Write-Host "launching deSPIRIA - play until it faults, then close the window"
$p = Start-Process -FilePath "$Root\deSPIRIA.exe" -WorkingDirectory $Root -PassThru
$p.WaitForExit()

$saved = Save-Log 'run'
if (-not $saved) { Write-Host 'no game.log was written'; exit 1 }

$text = Get-Content -LiteralPath $saved -Raw
$stop = ($text -split "`n" | Where-Object { $_ -match '^(stop|fault|guest|host):' }) -join "`n"
Write-Host "`nsaved $saved`n$stop"
if ($text -match 'unimplemented instruction') {
    Write-Host "`nFAULTED - this log is the evidence. Keep it." -ForegroundColor Yellow
    ($text -split "`n" | Where-Object { $_ -match 'called from|never reached|^0x' }) | Select-Object -First 40
} else {
    Write-Host "`nno fault in this run."
}

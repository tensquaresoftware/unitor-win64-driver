# Start Bridge with live console + log file for Matrix-Control Fail capture.
# Run from repo root AFTER midisrv is healthy. Leave this window open.
# Avoids PowerShell treating Bridge stderr as a terminating NativeCommandError.

$ErrorActionPreference = "Continue"
$root = (Get-Location).Path
if (-not (Test-Path (Join-Path $root "CMakeLists.txt"))) {
    Write-Error "Run from the Unitor-Win64-Driver repo root."
    exit 1
}

$logDir = Join-Path $root "tests\lab-logs\wms-preflight-6-3"
New-Item -ItemType Directory -Force -Path $logDir | Out-Null
$stamp = Get-Date -Format "yyyyMMddTHHmmss"
$log = Join-Path $logDir "bridge-matrix-control-$stamp.log"
$exe = Join-Path $root "builds\debug\Debug\Bridge.exe"

if (-not (Test-Path $exe)) {
    Write-Error "Bridge.exe not found: $exe"
    exit 1
}

Write-Host "LOG=$log"
Write-Host "Starting Bridge. Do Matrix-Control #1 then Next Patch."
Write-Host "Watch for: MIDI I/O pump failed / session ended unexpectedly"
Write-Host ""

$psi = New-Object System.Diagnostics.ProcessStartInfo
$psi.FileName = $exe
$psi.Arguments = "--start-session --dev-zadig --midi-backend=wms"
$psi.WorkingDirectory = $root
$psi.UseShellExecute = $false
$psi.RedirectStandardOutput = $true
$psi.RedirectStandardError = $true
$psi.CreateNoWindow = $false
$psi.StandardOutputEncoding = [System.Text.Encoding]::UTF8
$psi.StandardErrorEncoding = [System.Text.Encoding]::UTF8

$proc = New-Object System.Diagnostics.Process
$proc.StartInfo = $psi
$null = $proc.Start()

$writer = New-Object System.IO.StreamWriter($log, $false, [System.Text.Encoding]::UTF8)
$writer.AutoFlush = $true
$writer.WriteLine("# Bridge tee started_utc=$([DateTimeOffset]::UtcNow.ToString('o')) pid=$($proc.Id)")

$handler = {
    if (-not [string]::IsNullOrEmpty($EventArgs.Data)) {
        $line = $EventArgs.Data
        [Console]::Out.WriteLine($line)
        $Event.MessageData.WriteLine($line)
    }
}

$outSub = Register-ObjectEvent -InputObject $proc -EventName OutputDataReceived -Action $handler -MessageData $writer
$errSub = Register-ObjectEvent -InputObject $proc -EventName ErrorDataReceived -Action $handler -MessageData $writer
$proc.BeginOutputReadLine()
$proc.BeginErrorReadLine()

try {
    while (-not $proc.HasExited) {
        Start-Sleep -Milliseconds 200
    }
    Start-Sleep -Milliseconds 400
}
finally {
    Unregister-Event -SourceIdentifier $outSub.Name -ErrorAction SilentlyContinue
    Unregister-Event -SourceIdentifier $errSub.Name -ErrorAction SilentlyContinue
    $writer.WriteLine("# Bridge exited code=$($proc.ExitCode)")
    $writer.Close()
}

Write-Host ""
Write-Host "Bridge exited code=$($proc.ExitCode). Tail of log:"
Get-Content -LiteralPath $log -Tail 40
Write-Host "LOG=$log"

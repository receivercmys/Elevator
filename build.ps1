$script = Join-Path $PSScriptRoot "scripts\build.ps1"
& $script @args
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

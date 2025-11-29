param(
    [switch]$clean
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $MyInvocation.MyCommand.Path
$src = Join-Path $root 'src'
$bin = Join-Path $root 'bin'

if ($clean) {
    if (Test-Path $bin) {
        Write-Host "Removing binaries in $bin"
        Get-ChildItem -Path $bin -File -Force | Remove-Item -Force
    }
    exit 0
}

if (-not (Test-Path $bin)) { New-Item -ItemType Directory -Path $bin | Out-Null }

$gpp = Get-Command g++ -ErrorAction SilentlyContinue
if (-not $gpp) {
    Write-Host "g++ not found in PATH. Install MinGW/MSYS2 or add g++ to PATH." -ForegroundColor Yellow
    Write-Host "Alternatively use Visual Studio Developer Command Prompt and compile with cl.exe." -ForegroundColor Yellow
    exit 1
}

$files = @('dinic.cpp','edmonds_karp.cpp','ford_fulkerson.cpp','push_relabel.cpp','mincut_extractor.cpp')
foreach ($f in $files) {
    $srcfile = Join-Path $src $f
    if (-not (Test-Path $srcfile)) { Write-Host "Missing source $srcfile" -ForegroundColor Red; exit 1 }
    $outname = [System.IO.Path]::GetFileNameWithoutExtension($f) + '.exe'
    $outfile = Join-Path $bin $outname
    Write-Host "Compiling $srcfile -> $outfile"
    & g++ -O2 -std=c++17 $srcfile -o $outfile
    if ($LASTEXITCODE -ne 0) { Write-Host "Compilation failed for $f" -ForegroundColor Red; exit $LASTEXITCODE }
}

Write-Host "All binaries built in: $bin" -ForegroundColor Green
Write-Host "To run the demo pipeline, execute in PowerShell:" -ForegroundColor Cyan
Write-Host "  python dataset_generator.py" -ForegroundColor Cyan
Write-Host "  python run_algorithms.py datasets_demo.txt" -ForegroundColor Cyan
Write-Host "  python analyze_results.py" -ForegroundColor Cyan

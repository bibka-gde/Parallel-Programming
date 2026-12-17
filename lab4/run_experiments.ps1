$ErrorActionPreference = 'Stop'
$exe = Get-ChildItem -Path $PSScriptRoot -Filter 'MatrixMult_CUDA.exe' -Recurse -File | Select-Object -First 1 -ExpandProperty FullName
$generator = Get-ChildItem -Path $PSScriptRoot -Filter 'GenerateInput.exe' -Recurse -File | Select-Object -First 1 -ExpandProperty FullName
if (!$exe) { throw 'MatrixMult_CUDA.exe not found. Build the CUDA project using Release|x64.' }
if (!$generator) { throw 'GenerateInput.exe not found. Build the GenerateInput project using Release|x64.' }
New-Item -ItemType Directory -Force -Path (Join-Path $PSScriptRoot 'results') | Out-Null
Set-Location $PSScriptRoot
Remove-Item 'results\results.csv' -ErrorAction SilentlyContinue
$verify = Get-Command py -ErrorAction SilentlyContinue
foreach ($n in @(200, 400, 800, 1200, 1600)) {
    Write-Host "`n========== N=$n ==========" -ForegroundColor Cyan
    & $generator $n
    & $exe 'Input.txt'
    if ($LASTEXITCODE -ne 0) { throw "CUDA-программа завершилась с ошибкой при N=$n" }
    if ($verify) { py Verify.py } else { python Verify.py }
    if ($LASTEXITCODE -ne 0) { throw "Проверка NumPy не пройдена при N=$n" }
}
Write-Host "`nExperiments completed. CSV: results\results.csv"

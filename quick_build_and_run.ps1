# PC방 관리 프로그램 빠른 빌드 및 실행
# PowerShell 전용

$ErrorActionPreference = "Stop"

# UTF-8 인코딩 설정
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8

Write-Host "빌드 중..." -ForegroundColor Yellow

# 현재 스크립트 위치로 이동
$scriptPath = Split-Path -Parent ($MyInvocation.MyCommand.Source)
if ($scriptPath -eq '') {
    $scriptPath = Get-Location
}
Set-Location $scriptPath

# MSBuild 경로
$msbuildPath = "C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe"

# 프로젝트 파일
$slnFile = Join-Path $scriptPath "PC_Cafe_Manager.sln"

if (-not (Test-Path $slnFile)) {
    Write-Host "❌ 프로젝트 파일을 찾을 수 없습니다!" -ForegroundColor Red
    exit 1
}

# MSBuild 실행 (조용히)
& $msbuildPath $slnFile /p:Configuration=Debug /p:Platform=x64 /t:Rebuild /v:quiet /nologo 2>&1 | Out-Null

if ($LASTEXITCODE -eq 0) {
    Write-Host "✅ 빌드 완료!" -ForegroundColor Green
    
    # 프로그램 실행
    $exePath = Join-Path $scriptPath "x64\Debug\PC_Cafe_Manager.exe"
    if (Test-Path $exePath) {
        Write-Host "프로그램 실행 중..." -ForegroundColor Cyan
        Write-Host ""
        & $exePath
    } else {
        Write-Host "❌ 실행 파일을 찾을 수 없습니다!" -ForegroundColor Red
    }
} else {
    Write-Host "❌ 빌드 실패!" -ForegroundColor Red
    Write-Host "자세한 내용을 보려면 build.ps1를 실행하세요." -ForegroundColor Yellow
}

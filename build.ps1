# PC방 관리 프로그램 빌드 스크립트
# PowerShell 전용

$ErrorActionPreference = "Stop"

# UTF-8 인코딩 설정
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8
[Console]::InputEncoding = [System.Text.Encoding]::UTF8

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "       PC방 관리 프로그램 빌드 중..." -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

# 현재 스크립트 위치로 이동
$scriptPath = Split-Path -Parent ($MyInvocation.MyCommand.Source)
if ($scriptPath -eq '') {
    $scriptPath = Get-Location
}
Set-Location $scriptPath

# 디버그: 현재 위치 출력
Write-Host "작업 디렉토리: $scriptPath" -ForegroundColor Gray

# MSBuild 경로 찾기
$msbuildPath = "C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe"

if (-not (Test-Path $msbuildPath)) {
    # vswhere를 사용하여 MSBuild 찾기
    $vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
    
    if (Test-Path $vswhere) {
        $foundPath = & $vswhere -latest -requires Microsoft.Component.MSBuild -find "MSBuild\**\Bin\MSBuild.exe" | Select-Object -First 1
        if ($foundPath) {
            $msbuildPath = $foundPath
        }
    }
}

# 프로젝트 파일 찾기
$slnFile = Join-Path $scriptPath "PC_Cafe_Manager.sln"
if (-not (Test-Path $slnFile)) {
    Write-Host "❌ 프로젝트 파일을 찾을 수 없습니다: $slnFile" -ForegroundColor Red
    Read-Host "계속하려면 Enter 키를 누르세요"
    exit 1
}

if (-not (Test-Path $msbuildPath)) {
    Write-Host "❌ MSBuild를 찾을 수 없습니다!" -ForegroundColor Red
    Write-Host "Visual Studio 2022가 설치되어 있는지 확인하세요." -ForegroundColor Yellow
    Read-Host "계속하려면 Enter 키를 누르세요"
    exit 1
}

Write-Host "MSBuild 경로: $msbuildPath" -ForegroundColor Green
Write-Host ""
Write-Host "프로젝트 리빌드 시작..." -ForegroundColor Yellow
Write-Host ""

# MSBuild 실행
& $msbuildPath $slnFile /p:Configuration=Debug /p:Platform=x64 /t:Rebuild /v:minimal /nologo

if ($LASTEXITCODE -ne 0) {
    Write-Host ""
    Write-Host "========================================" -ForegroundColor Red
    Write-Host "         ❌ 빌드 실패!" -ForegroundColor Red
    Write-Host "========================================" -ForegroundColor Red
    Read-Host "계속하려면 Enter 키를 누르세요"
    exit 1
}

Write-Host ""
Write-Host "========================================" -ForegroundColor Green
Write-Host "         ✅ 빌드 성공!" -ForegroundColor Green
Write-Host "========================================" -ForegroundColor Green
Write-Host ""
Write-Host "실행 파일: x64\Debug\PC_Cafe_Manager.exe" -ForegroundColor Cyan
Write-Host ""
Write-Host "프로그램을 실행하시겠습니까? (Y/N): " -NoNewline -ForegroundColor Yellow
$response = Read-Host

if ($response -eq 'Y' -or $response -eq 'y') {
    $exePath = Join-Path $scriptPath "x64\Debug\PC_Cafe_Manager.exe"
    if (Test-Path $exePath) {
        Write-Host ""
        Write-Host "프로그램을 실행합니다..." -ForegroundColor Green
        Write-Host ""
        & $exePath
    } else {
        Write-Host "실행 파일을 찾을 수 없습니다!" -ForegroundColor Red
        Read-Host "계속하려면 Enter 키를 누르세요"
    }
}

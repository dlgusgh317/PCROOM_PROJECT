# GitHub 업로드 스크립트
$ErrorActionPreference = "Stop"

# Git 설치 확인
if (-not (Get-Command git -ErrorAction SilentlyContinue)) {
    Write-Host "오류: Git이 설치되어 있지 않습니다." -ForegroundColor Red
    Write-Host "Git을 설치하려면 다음 사이트를 방문하세요: https://git-scm.com/download/win" -ForegroundColor Yellow
    exit 1
}

# 현재 디렉토리 확인
$projectRoot = Split-Path -Parent $MyInvocation.MyCommand.Path
Write-Host "프로젝트 디렉토리: $projectRoot" -ForegroundColor Green

# Git 초기화 확인
if (-not (Test-Path ".git")) {
    Write-Host "Git 리포지토리를 초기화하는 중..." -ForegroundColor Yellow
    git init
    if ($LASTEXITCODE -ne 0) {
        Write-Host "Git 초기화 실패" -ForegroundColor Red
        exit 1
    }
} else {
    Write-Host "Git 리포지토리가 이미 초기화되어 있습니다." -ForegroundColor Green
}

# 리모트 확인
$remoteExists = git remote get-url origin 2>$null
if ($LASTEXITCODE -ne 0) {
    Write-Host "리모트 리포지토리를 추가하는 중..." -ForegroundColor Yellow
    git remote add origin https://github.com/dlgusgh317/PCROOM_PROJECT.git
} else {
    Write-Host "리모트 리포지토리가 이미 설정되어 있습니다: $remoteExists" -ForegroundColor Green
    Write-Host "리모트를 업데이트하는 중..." -ForegroundColor Yellow
    git remote set-url origin https://github.com/dlgusgh317/PCROOM_PROJECT.git
}

# 모든 파일 추가
Write-Host "변경사항을 스테이징하는 중..." -ForegroundColor Yellow
git add .

# 커밋
$hasChanges = git diff --cached --quiet
if (-not $hasChanges) {
    Write-Host "변경사항이 없습니다." -ForegroundColor Yellow
} else {
    Write-Host "변경사항을 커밋하는 중..." -ForegroundColor Yellow
    git commit -m "Initial commit: PC방 관리 프로그램 전체 프로젝트"
    if ($LASTEXITCODE -ne 0) {
        Write-Host "커밋 실패" -ForegroundColor Red
        exit 1
    }
}

# 기본 브랜치를 main으로 설정
git branch -M main 2>$null

# GitHub에 푸시
Write-Host "GitHub에 푸시하는 중..." -ForegroundColor Yellow
Write-Host "주의: GitHub 인증이 필요할 수 있습니다." -ForegroundColor Yellow
git push -u origin main

if ($LASTEXITCODE -eq 0) {
    Write-Host "성공적으로 GitHub에 업로드되었습니다!" -ForegroundColor Green
    Write-Host "리포지토리 URL: https://github.com/dlgusgh317/PCROOM_PROJECT" -ForegroundColor Cyan
} else {
    Write-Host "푸시 실패. 다음을 확인하세요:" -ForegroundColor Red
    Write-Host "1. GitHub 인증 정보" -ForegroundColor Yellow
    Write-Host "2. 리포지토리 접근 권한" -ForegroundColor Yellow
    Write-Host "3. 네트워크 연결" -ForegroundColor Yellow
}


@echo off
chcp 65001 >nul
echo ========================================
echo GitHub 업로드 스크립트
echo ========================================
echo.

REM Git 설치 확인
where git >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo [오류] Git이 설치되어 있지 않습니다.
    echo Git을 설치하려면 다음 사이트를 방문하세요: https://git-scm.com/download/win
    pause
    exit /b 1
)

echo [1/5] Git 리포지토리 초기화 확인 중...
if not exist .git (
    git init
    if %ERRORLEVEL% NEQ 0 (
        echo [오류] Git 초기화 실패
        pause
        exit /b 1
    )
    echo Git 리포지토리가 초기화되었습니다.
) else (
    echo Git 리포지토리가 이미 존재합니다.
)

echo.
echo [2/5] 리모트 리포지토리 설정 중...
git remote get-url origin >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    git remote add origin https://github.com/dlgusgh317/PCROOM_PROJECT.git
    echo 리모트 리포지토리가 추가되었습니다.
) else (
    git remote set-url origin https://github.com/dlgusgh317/PCROOM_PROJECT.git
    echo 리모트 리포지토리가 업데이트되었습니다.
)

echo.
echo [3/5] 파일 스테이징 중...
git add .
if %ERRORLEVEL% NEQ 0 (
    echo [오류] 파일 추가 실패
    pause
    exit /b 1
)
echo 파일이 스테이징되었습니다.

echo.
echo [4/5] 커밋 중...
git commit -m "Initial commit: PC방 관리 프로그램 전체 프로젝트"
if %ERRORLEVEL% NEQ 0 (
    echo 커밋할 변경사항이 없거나 이미 커밋되어 있습니다.
) else (
    echo 변경사항이 커밋되었습니다.
)

echo.
echo [5/5] 기본 브랜치를 main으로 설정 중...
git branch -M main 2>nul

echo.
echo ========================================
echo GitHub에 푸시하는 중...
echo ========================================
echo.
echo [주의] GitHub 인증이 필요할 수 있습니다.
echo GitHub 사용자 이름과 비밀번호(또는 Personal Access Token)를 입력하세요.
echo.
git push -u origin main

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ========================================
    echo [성공] GitHub에 업로드되었습니다!
    echo ========================================
    echo 리포지토리 URL: https://github.com/dlgusgh317/PCROOM_PROJECT
    echo.
) else (
    echo.
    echo ========================================
    echo [오류] 푸시 실패
    echo ========================================
    echo 다음을 확인하세요:
    echo 1. GitHub 인증 정보
    echo 2. 리포지토리 접근 권한
    echo 3. 네트워크 연결
    echo.
    echo Personal Access Token이 필요한 경우:
    echo https://github.com/settings/tokens 에서 생성하세요.
    echo.
)

pause


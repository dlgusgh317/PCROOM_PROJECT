@echo off
chcp 65001 >nul 2>&1
echo ========================================
echo       PC방 관리 프로그램 빌드 중...
echo ========================================
echo.

cd /d "%~dp0"

rem Visual Studio 2022 빌드 도구 찾기
set VSWHERE="%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist %VSWHERE% (
    set VSWHERE="%ProgramFiles%\Microsoft Visual Studio\Installer\vswhere.exe"
)

for /f "usebackq tokens=*" %%i in (`%VSWHERE% -latest -requires Microsoft.Component.MSBuild -find MSBuild\**\Bin\MSBuild.exe`) do (
    set MSBUILD=%%i
)

if not defined MSBUILD (
    echo MSBuild를 찾을 수 없습니다.
    echo Visual Studio 2022가 설치되어 있는지 확인하세요.
    pause
    exit /b 1
)

echo MSBuild 경로: %MSBUILD%
echo.
echo 프로젝트 리빌드 시작...
echo.

"%MSBUILD%" PC_Cafe_Manager.sln /p:Configuration=Debug /p:Platform=x64 /t:Rebuild /v:minimal /nologo

if errorlevel 1 (
    echo.
    echo ========================================
    echo         ❌ 빌드 실패!
    echo ========================================
    pause
    exit /b 1
)

echo.
echo ========================================
echo         ✅ 빌드 성공!
echo ========================================
echo.
echo 실행 파일: x64\Debug\PC_Cafe_Manager.exe
echo.
pause



@echo off
chcp 65001 >nul
cd /d "%~dp0"
"C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe" PC_Cafe_Manager.sln /p:Configuration=Debug /p:Platform=x64 /t:Rebuild /v:minimal
if errorlevel 1 (
    echo.
    echo 빌드 실패!
    pause
    exit /b 1
) else (
    echo.
    echo 빌드 성공!
    pause
)



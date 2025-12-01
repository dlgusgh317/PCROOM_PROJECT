@echo off
chcp 65001 >nul
cd /d "%~dp0"
echo.
echo ========================================
echo    PC방 관리 프로그램을 시작합니다...
echo ========================================
echo.
x64\Debug\PC_Cafe_Manager.exe
pause



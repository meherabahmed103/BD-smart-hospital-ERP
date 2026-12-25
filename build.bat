
@echo off
cd /d "%~dp0"

title BD SMART HOSPITAL SYSTEM

echo ==============================
echo   BD SMART HOSPITAL SYSTEM
echo ==============================

echo.
echo Project Directory: %CD%
echo.

gcc -std=c11 -Wall -Wextra main.c common.c module1.c module2.c module3.c module4.c -o hospital.exe

if errorlevel 1 (
    echo.
    echo Compilation Failed!
    pause
    exit /b
)

echo.
echo Compilation Successful!
echo Starting Hospital System...
echo.

hospital.exe

pause

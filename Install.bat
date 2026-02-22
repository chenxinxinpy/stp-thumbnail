@echo off
echo ========================================
echo   STP Thumbnail Handler v1.0
echo   Installer
echo ========================================
echo.
echo This will install the STEP file thumbnail handler.
echo This requires Administrator privileges.
echo.
pause

powershell -ExecutionPolicy Bypass -File "%~dp0Install.ps1"

pause

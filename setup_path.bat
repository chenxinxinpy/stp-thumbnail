@echo off
setlocal enabledelayedexpansion

echo ========================================
echo   Update DLL Path for STP Thumbnail
echo ========================================
echo.

:: Get the directory where this script is located
set "SCRIPT_DIR=%~dp0"
set "SCRIPT_DIR=%SCRIPT_DIR:~0,-1%"

:: Add to system PATH (User)
echo Adding bin folder to PATH...
setx PATH "%SCRIPT_DIR%\bin;%PATH%" >nul 2>&1

echo.
echo Added: %SCRIPT_DIR%\bin
echo to system PATH
echo.
echo IMPORTANT: Please restart Windows Explorer
echo to apply the changes:
echo   1. Press Ctrl+Shift+Esc to open Task Manager
echo   2. Find "Windows Explorer" in the list
echo   3. Right-click and select "Restart"
echo.
pause

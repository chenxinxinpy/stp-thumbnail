@echo off
setlocal

echo ========================================
echo   Fix DLL Path for STP Thumbnail
echo ========================================
echo.

:: Get the directory where this script is located
set "SCRIPT_DIR=%~dp0"
set "SCRIPT_DIR=%SCRIPT_DIR:~0,-1%"

:: Add to user PATH
setx PATH "%SCRIPT_DIR%\bin;%PATH%" >nul 2>&1

:: Also add to system PATH (requires admin)
echo Adding to system PATH...
set "OLD_PATH="
for /f "tokens=2*" %%a in ('reg query "HKLM\SYSTEM\CurrentControlSet\Control\Session Manager\Environment" /v Path 2^>nul') do set "OLD_PATH=%%b"

if not "%OLD_PATH%"=="" (
    reg add "HKLM\SYSTEM\CurrentControlSet\Control\Session Manager\Environment" /v Path /t REG_EXPAND_SZ /d "%SCRIPT_DIR%\bin;%OLD_PATH%" /f >nul 2>&1
)

echo.
echo Added %SCRIPT_DIR%\bin to PATH
echo.
echo IMPORTANT: You need to LOG OFF and LOG ON again
echo or restart your computer for the PATH change to take effect.
echo.
echo After logging back in, the thumbnails should work.
echo.
pause

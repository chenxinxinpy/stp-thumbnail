@echo off
setlocal enabledelayedexpansion

echo ========================================
echo   STP/STEP Thumbnail Handler Installer
echo ========================================
echo.

:: Check for admin privileges
net session >nul 2>&1
if %errorlevel% neq 0 (
    echo ERROR: This script requires Administrator privileges.
    echo Please right-click and select "Run as administrator"
    pause
    exit /b 1
)

:: Get the directory where this script is located
set "SCRIPT_DIR=%~dp0"
set "SCRIPT_DIR=%SCRIPT_DIR:~0,-1%"

:: Path to the DLL
set "DLL_PATH=%SCRIPT_DIR%\bin\STPThumbnailHandler.dll"

:: Check if DLL exists
if not exist "%DLL_PATH%" (
    echo ERROR: DLL not found at: %DLL_PATH%
    echo Please build the project first.
    pause
    exit /b 1
)

echo DLL found: %DLL_PATH%
echo.

:: CLSID for our thumbnail provider
set "CLSID={7ED05302-6A2E-4D9D-B8C8-4E4D7F1C5E3A}"

:: Register COM object manually (since our DLL doesn't export DllRegisterServer properly)
echo Registering COM object...
reg add "HKLM\SOFTWARE\Classes\CLSID\%CLSID%" /ve /d "STPThumbnailProvider" /f >nul 2>&1
reg add "HKLM\SOFTWARE\Classes\CLSID\%CLSID%\InprocServer32" /ve /d "%DLL_PATH%" /f >nul 2>&1
reg add "HKLM\SOFTWARE\Classes\CLSID\%CLSID%\InprocServer32" /v "ThreadingModel" /d "Apartment" /f >nul 2>&1

:: Register for .stp files (both user and system)
echo Registering for .stp files...
reg add "HKLM\SOFTWARE\Classes\.stp\ShellEx\{e357fccd-a995-4576-b01f-234630154e96}" /ve /d "%CLSID%" /f >nul 2>&1
reg add "HKLM\SOFTWARE\Classes\SystemFileAssociations\.stp\ShellEx\{e357fccd-a995-4576-b01f-234630154e96}" /ve /d "%CLSID%" /f >nul 2>&1

:: Register for .step files
echo Registering for .step files...
reg add "HKLM\SOFTWARE\Classes\.step\ShellEx\{e357fccd-a995-4576-b01f-234630154e96}" /ve /d "%CLSID%" /f >nul 2>&1
reg add "HKLM\SOFTWARE\Classes\SystemFileAssociations\.step\ShellEx\{e357fccd-a995-4576-b01f-234630154e96}" /ve /d "%CLSID%" /f >nul 2>&1

:: Also register for HKCU (current user)
reg add "HKCU\SOFTWARE\Classes\CLSID\%CLSID%" /ve /d "STPThumbnailProvider" /f >nul 2>&1
reg add "HKCU\SOFTWARE\Classes\CLSID\%CLSID%\InprocServer32" /ve /d "%DLL_PATH%" /f >nul 2>&1
reg add "HKCU\SOFTWARE\Classes\CLSID\%CLSID%\InprocServer32" /v "ThreadingModel" /d "Apartment" /f >nul 2>&1

reg add "HKCU\SOFTWARE\Classes\.stp\ShellEx\{e357fccd-a995-4576-b01f-234630154e96}" /ve /d "%CLSID%" /f >nul 2>&1
reg add "HKCU\SOFTWARE\Classes\SystemFileAssociations\.stp\ShellEx\{e357fccd-a995-4576-b01f-234630154e96}" /ve /d "%CLSID%" /f >nul 2>&1
reg add "HKCU\SOFTWARE\Classes\.step\ShellEx\{e357fccd-a995-4576-b01f-234630154e96}" /ve /d "%CLSID%" /f >nul 2>&1
reg add "HKCU\SOFTWARE\Classes\SystemFileAssociations\.step\ShellEx\{e357fccd-a995-4576-b01f-234630154e96}" /ve /d "%CLSID%" /f >nul 2>&1

echo.
echo ========================================
echo   Installation Complete!
echo ========================================
echo.
echo The thumbnail handler has been registered.
echo.
echo IMPORTANT: Please restart Windows Explorer
echo to see the changes:
echo   1. Press Ctrl+Shift+Esc to open Task Manager
echo   2. Find "Windows Explorer" in the list
echo   3. Right-click and select "Restart"
echo.
echo To test: Open File Explorer and navigate
echo to a folder containing .stp or .step files.
echo.
pause

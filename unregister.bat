@echo off
setlocal enabledelayedexpansion

echo ========================================
echo   STP/STEP Thumbnail Handler Uninstaller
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

:: CLSID for our thumbnail provider
set "CLSID={7ED05302-6A2E-4D9D-B8C8-4E4D7F1C5E3A}"

:: Unregister from HKLM
echo Removing from HKLM...
reg delete "HKLM\SOFTWARE\Classes\CLSID\%CLSID%" /f >nul 2>&1
reg delete "HKLM\SOFTWARE\Classes\.stp\ShellEx\{e357fccd-a995-4576-b01f-234630154e96}" /f >nul 2>&1
reg delete "HKLM\SOFTWARE\Classes\SystemFileAssociations\.stp\ShellEx\{e357fccd-a995-4576-b01f-234630154e96}" /f >nul 2>&1
reg delete "HKLM\SOFTWARE\Classes\.step\ShellEx\{e357fccd-a995-4576-b01f-234630154e96}" /f >nul 2>&1
reg delete "HKLM\SOFTWARE\Classes\SystemFileAssociations\.step\ShellEx\{e357fccd-a995-4576-b01f-234630154e96}" /f >nul 2>&1

:: Unregister from HKCU
echo Removing from HKCU...
reg delete "HKCU\SOFTWARE\Classes\CLSID\%CLSID%" /f >nul 2>&1
reg delete "HKCU\SOFTWARE\Classes\.stp\ShellEx\{e357fccd-a995-4576-b01f-234630154e96}" /f >nul 2>&1
reg delete "HKCU\SOFTWARE\Classes\SystemFileAssociations\.stp\ShellEx\{e357fccd-a995-4576-b01f-234630154e96}" /f >nul 2>&1
reg delete "HKCU\SOFTWARE\Classes\.step\ShellEx\{e357fccd-a995-4576-b01f-234630154e96}" /f >nul 2>&1
reg delete "HKCU\SOFTWARE\Classes\SystemFileAssociations\.step\ShellEx\{e357fccd-a995-4576-b01f-234630154e96}" /f >nul 2>&1

echo.
echo ========================================
echo   Uninstallation Complete!
echo ========================================
echo.
echo The thumbnail handler has been removed.
echo Please restart Windows Explorer.
echo.
pause

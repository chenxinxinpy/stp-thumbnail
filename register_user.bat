@echo off
setlocal

echo ========================================
echo   STP Thumbnail Handler Installer (User)
echo ========================================
echo.

:: Path to the DLL
set "DLL_PATH=%USERPROFILE%\project\stpyulan\bin\STPThumbnailHandler.dll"

:: Adjust path based on actual location
if not exist "%DLL_PATH%" (
    set "DLL_PATH=C:\Users\cxxyt\project\stpyulan\bin\STPThumbnailHandler.dll"
)

echo DLL path: %DLL_PATH%
echo.

:: CLSID for our thumbnail provider
set "CLSID={7ED05302-6A2E-4D9D-B8C8-4E4D7F1C5E3A}"

:: Register COM object in HKCU (current user - no admin needed)
echo Registering COM object in HKCU...
reg add "HKCU\SOFTWARE\Classes\CLSID\%CLSID%" /ve /d "STPThumbnailProvider" /f >nul 2>&1
reg add "HKCU\SOFTWARE\Classes\CLSID\%CLSID%\InprocServer32" /ve /d "%DLL_PATH%" /f >nul 2>&1
reg add "HKCU\SOFTWARE\Classes\CLSID\%CLSID%\InprocServer32" /v "ThreadingModel" /d "Apartment" /f >nul 2>&1

:: Register for .stp files in HKCU
echo Registering for .stp files...
reg add "HKCU\SOFTWARE\Classes\.stp\ShellEx\{e357fccd-a995-4576-b01f-234630154e96}" /ve /d "%CLSID%" /f >nul 2>&1
reg add "HKCU\SOFTWARE\Classes\SystemFileAssociations\.stp\ShellEx\{e357fccd-a995-4576-b01f-234630154e96}" /ve /d "%CLSID%" /f >nul 2>&1

:: Register for .step files in HKCU
echo Registering for .step files...
reg add "HKCU\SOFTWARE\Classes\.step\ShellEx\{e357fccd-a995-4576-b01f-234630154e96}" /ve /d "%CLSID%" /f >nul 2>&1
reg add "HKCU\SOFTWARE\Classes\SystemFileAssociations\.step\ShellEx\{e357fccd-a995-4576-b01f-234630154e96}" /ve /d "%CLSID%" /f >nul 2>&1

echo.
echo ========================================
echo   Installation Complete!
echo ========================================
echo.
echo The thumbnail handler has been registered (HKCU).
echo.

:: Clear Explorer cache and restart
echo Clearing thumbnail cache...
ie4uinit.exe -show >nul 2>&1

echo.
echo IMPORTANT: Please RESTART Windows Explorer
echo   - Press Ctrl+Shift+Esc to open Task Manager
echo   - Find "Windows Explorer" and click "Restart"
echo.
echo To test: Open File Explorer and navigate
echo to a folder containing .stp or .step files.
echo.

pause

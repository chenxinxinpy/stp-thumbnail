@echo off
setlocal enabledelayedexpansion

echo ========================================
echo   STP Thumbnail Diagnostics
echo ========================================
echo.

:: Check DLL exists
echo [1] Checking DLL...
set "DLL_PATH=C:\Users\cxxyt\project\stpyulan\bin\STPThumbnailHandler.dll"
if exist "%DLL_PATH%" (
    echo     DLL exists: %DLL_PATH%
    dir "%DLL_PATH%" | findstr /i "STPThumbnailHandler"
) else (
    echo     ERROR: DLL not found!
    goto :end
)
echo.

:: Check CLSID registration
echo [2] Checking CLSID registration...
set "CLSID={7ED05302-6A2E-4D9D-B8C8-4E4D7F1C5E3A}"

reg query "HKLM\SOFTWARE\Classes\CLSID\%CLSID%" >nul 2>&1
if %errorlevel% equ 0 (
    echo     CLSID registered in HKLM
    reg query "HKLM\SOFTWARE\Classes\CLSID\%CLSID%\InprocServer32" /ve
) else (
    echo     CLSID NOT registered in HKLM
)

reg query "HKCU\SOFTWARE\Classes\CLSID\%CLSID%" >nul 2>&1
if %errorlevel% equ 0 (
    echo     CLSID registered in HKCU
    reg query "HKCU\SOFTWARE\Classes\CLSID\%CLSID%\InprocServer32" /ve
) else (
    echo     CLSID NOT registered in HKCU
)
echo.

:: Check .stp file association
echo [3] Checking .stp handler...
reg query "HKLM\SOFTWARE\Classes\.stp\ShellEx\{e357fccd-a995-4576-b01f-234630154e96}" >nul 2>&1
if %errorlevel% equ 0 (
    echo     .stp handler registered in HKLM
    reg query "HKLM\SOFTWARE\Classes\.stp\ShellEx\{e357fccd-a995-4576-b01f-234630154e96}" /ve
) else (
    echo     .stp handler NOT registered in HKLM
)
echo.

:: Check if test file exists
echo [4] Checking test file...
if exist "C:\Users\cxxyt\project\stpyulan\test.stp" (
    echo     test.stp exists
) else (
    echo     test.stp NOT found
)
echo.

:: Check Windows Explorer process
echo [5] Checking Explorer...
tasklist /FI "IMAGENAME eq explorer.exe" | findstr /i "explorer.exe"
echo.

:: Clear thumbnail cache suggestion
echo [6] To clear thumbnail cache, run:
echo     ie4uinit.exe -show
echo     or restart Explorer
echo.

:end
echo ========================================
pause

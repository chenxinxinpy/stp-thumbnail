@echo off
echo ========================================
echo STP Thumbnail Handler Setup
echo ========================================
echo.

:: Check for admin
net session >nul 2>&1
if %errorlevel% neq 0 (
    echo Running without admin - limited functionality
)

echo Step 1: Delete old System32 DLL...
del /f /q C:\Windows\System32\STPThumbnailHandler.dll 2>nul
echo OK

echo.
echo Step 2: Remove broken registry entries...
reg delete "HKEY_CLASSES_ROOT\.stp\shellex\{8895b1c6-b41f-4c1c-a562-0d564250836f}" /f 2>nul
echo OK

echo.
echo Step 3: Register DLL...
regsvr32 /s "C:\Users\cxxyt\project\stpyulan\build\bin\Release\STPThumbnailHandler.dll"
if %errorlevel% neq 0 (
    echo WARNING: regsvr32 returned error (may still work)
)

echo.
echo Step 4: Refresh cache...
ie4uinit.exe -show

echo.
echo Done!
pause

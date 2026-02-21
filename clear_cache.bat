@echo off
echo ========================================
echo   Clear Thumbnail Cache
echo ========================================
echo.

:: Kill Explorer
taskkill /f /im explorer.exe >nul 2>&1

:: Clear thumbnail cache
del /q /f "%LOCALAPPDATA%\IconCache.db" >nul 2>&1
del /q /f "%LOCALAPPDATA%\Microsoft\Windows\Explorer\iconcache_*.db" >nul 2>&1

:: Restart Explorer
start explorer.exe

echo.
echo Thumbnail cache cleared!
echo Explorer restarted.
echo.
echo Now wait a moment and check your .stp files.
echo.
pause

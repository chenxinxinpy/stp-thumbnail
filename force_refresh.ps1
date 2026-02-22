# Force reload thumbnail handler
Write-Host "Stopping Explorer..."

# Kill all Explorer processes
Get-Process -Name explorer -ErrorAction SilentlyContinue | Stop-Process -Force -ErrorAction SilentlyContinue
Start-Sleep -Seconds 2

# Clear all thumbnail caches
$cachePaths = @(
    "$env:LOCALAPPDATA\Microsoft\Windows\Explorer\thumbcache_*.db",
    "$env:LOCALAPPDATA\IconCache.db"
)

foreach ($path in $cachePaths) {
    Get-ChildItem -Path (Split-Path $path -Parent) -Filter (Split-Path $path -Leaf) -ErrorAction SilentlyContinue | Remove-Item -Force -ErrorAction SilentlyContinue
}

Write-Host "Cache cleared."

# Restart Explorer
Start-Process explorer.exe
Start-Sleep -Seconds 3

Write-Host "Explorer restarted."
Write-Host "Please check if .stp files now show thumbnails."
Write-Host "If not, please check the thumb.log file for errors."

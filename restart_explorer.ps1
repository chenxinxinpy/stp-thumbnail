# Restart Explorer and refresh thumbnails
Write-Host "Restarting Windows Explorer..."

# Kill Explorer
Stop-Process -Name explorer -Force -ErrorAction SilentlyContinue

# Wait a moment
Start-Sleep -Seconds 2

# Clear icon cache
$iconCachePath = "$env:LOCALAPPDATA\IconCache.db"
if (Test-Path $iconCachePath) {
    Remove-Item $iconCachePath -Force -ErrorAction SilentlyContinue
    Write-Host "Icon cache cleared"
}

# Clear thumbnail cache
$thumbCachePath = "$env:LOCALAPPDATA\Microsoft\Windows\Explorer"
if (Test-Path $thumbCachePath) {
    Get-ChildItem $thumbCachePath -Filter "thumbcache_*.db" -ErrorAction SilentlyContinue | Remove-Item -Force -ErrorAction SilentlyContinue
    Write-Host "Thumbnail cache cleared"
}

# Restart Explorer
Start-Process explorer.exe

Write-Host "Explorer restarted. Please wait a moment and check .stp files."

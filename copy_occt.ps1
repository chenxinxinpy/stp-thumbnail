# Fresh copy of OpenCascade DLLs
$src = "C:\Program Files\opencascade-7.9.3-vc14-64-combined\opencascade-7.9.3-vc14-64\win64\vc14\bin"
$dest = "C:\Windows\System32"

Write-Host "Copying OpenCascade DLLs from:"
Write-Host "  Source: $src"
Write-Host "  Dest:   $dest"
Write-Host ""

$count = 0
Get-ChildItem -Path $src -Filter "*.dll" | ForEach-Object {
    $destFile = Join-Path $dest $_.Name
    try {
        Copy-Item -Path $_.FullName -Destination $dest -Force -ErrorAction Stop
        $count++
    } catch {
        Write-Host "Failed: $($_.Name)"
    }
}

Write-Host "Copied $count DLL files"

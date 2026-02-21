# Copy all OpenCascade DLLs to System32
$binPath = "C:\Users\cxxyt\project\stpyulan\bin"
$sys32 = "C:\Windows\System32"

Write-Host "Copying all DLLs from $binPath to $sys32"

Get-ChildItem -Path $binPath -Filter "*.dll" | ForEach-Object {
    $dest = Join-Path $sys32 $_.Name
    try {
        Copy-Item -Path $_.FullName -Destination $dest -Force -ErrorAction Stop
        Write-Host "Copied: $($_.Name)"
    } catch {
        Write-Host "Failed: $($_.Name)"
    }
}

Write-Host "Done!"

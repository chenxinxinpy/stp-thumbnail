# Add OpenCascade to PATH for current process
$occtPath = "C:\opencascade\opencascade-7.9.3-vc14-64\win64\vc14\bin"
$env:PATH = "$env.PATH;$occtPath"
Write-Host "Added to PATH: $occtPath"
Write-Host "Current PATH: $env:PATH"

# Now try to register the DLL
$ dllPath = "C:\Users\cxxyt\project\stpyulan\build\bin\Release\STPThumbnailHandler.dll"
$dllPath = "C:\Users\cxxyt\project\stpyulan\build\bin\Release\STPThumbnailHandler.dll"

Write-Host ""
Write-Host "Registering DLL..."
$proc = Start-Process -FilePath "regsvr32" -ArgumentList $dllPath -NoNewWindow -Wait -PassThru
Write-Host "Exit code: $($proc.ExitCode)"

# Refresh thumbnail cache
Write-Host ""
Write-Host "Refreshing thumbnail cache..."
Start-Process -FilePath "ie4uinit.exe" -ArgumentList "-show" -NoNewWindow -Wait

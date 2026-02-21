$binPath = "C:\Users\cxxyt\project\stpyulan\bin"

# Set DLL search path in registry
Set-ItemProperty -Path 'HKCU:\Software\Classes\CLSID\{7ED05302-6A2E-4D9D-B8C8-4E4D7F1C5E3A}\InprocServer32' -Name 'NativeSearchPath' -Value $binPath

Write-Host "Added NativeSearchPath: $binPath"

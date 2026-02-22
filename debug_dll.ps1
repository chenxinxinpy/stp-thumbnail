# Add bin to path and test
$env:Path = "C:\Users\cxxyt\project\stpyulan\bin;" + $env:Path

Add-Type -Namespace W -Name N -MemberDefinition @"
[DllImport("kernel32.dll")]
public static extern IntPtr LoadLibrary(string lpFileName);
[DllImport("kernel32.dll")]
public static extern IntPtr GetProcAddress(IntPtr hModule, string lpProcName);
[DllImport("kernel32.dll")]
public static extern bool FreeLibrary(IntPtr hModule);
"@

Write-Host "Testing TKernel.dll..."
$h = [W.N]::LoadLibrary("TKernel.dll")
if ($h -ne [IntPtr]::Zero) {
    Write-Host "  TKernel.dll loaded OK"
    $p = [W.N]::GetProcAddress($h, "?New@Standard_Integer@Standard@@SA?AV12@H@Z")
    if ($p -ne [IntPtr]::Zero) {
        Write-Host "  Standard_Integer function found"
    } else {
        Write-Host "  Standard_Integer function NOT found"
    }
    [W.N]::FreeLibrary($h) | Out-Null
} else {
    Write-Host "  Failed to load TKernel.dll"
}

Write-Host ""
Write-Host "Testing STPThumbnailHandler.dll..."
$h2 = [W.N]::LoadLibrary("C:\Users\cxxyt\project\stpyulan\bin\STPThumbnailHandler.dll")
if ($h2 -ne [IntPtr]::Zero) {
    Write-Host "  STPThumbnailHandler.dll loaded OK"
    [W.N]::FreeLibrary($h2) | Out-Null
} else {
    $err = [System.Runtime.InteropServices.Marshal]::GetLastWin32Error()
    Write-Host "  Failed to load. Error: $err"
}

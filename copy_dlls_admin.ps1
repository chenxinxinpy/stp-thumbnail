# Run this as Administrator
# This copies all DLLs to System32

$binPath = "C:\Users\cxxyt\project\stpyulan\bin"
$sys32 = "C:\Windows\System32"

Write-Host "Copying DLLs from $binPath to $sys32..."

# Copy all DLLs
Get-ChildItem -Path $binPath -Filter "*.dll" | ForEach-Object {
    $dest = Join-Path $sys32 $_.Name
    try {
        Copy-Item -Path $_.FullName -Destination $dest -Force -ErrorAction Stop
        Write-Host "Copied: $($_.Name)"
    } catch {
        Write-Host "Failed to copy: $($_.Name) - $_"
    }
}

Write-Host ""
Write-Host "Done! Now testing DLL loading..."

# Test loading TKernel
Add-Type -MemberDefinition @"
[DllImport("kernel32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
public static extern IntPtr LoadLibrary(string lpFileName);
"@ -Name "Kernel32" -Namespace "Win32" -PassThru

$h = [Win32.Kernel32]::LoadLibrary("TKernel.dll")
$err = [System.Runtime.InteropServices.Marshal]::GetLastWin32Error()
if ($h -ne [IntPtr]::Zero) {
    Write-Host "SUCCESS! TKernel.dll loaded from System32"
    [Win32.Kernel32]::FreeLibrary($h) | Out-Null
} else {
    Write-Host "Failed. Error code: $err"
}

# Run this as Administrator
# This adds the bin folder to system PATH

$binPath = "C:\Users\cxxyt\project\stpyulan\bin"

# Get current system PATH
$currentPath = [Environment]::GetEnvironmentVariable("PATH", "Machine")

# Check if already in PATH
if ($currentPath -notlike "*$binPath*") {
    # Add to PATH
    $newPath = "$binPath;$currentPath"
    [Environment]::SetEnvironmentVariable("PATH", $newPath, "Machine")
    Write-Host "Added to system PATH: $binPath"
    Write-Host "Please restart your computer for changes to take effect."
} else {
    Write-Host "Path already exists in system PATH"
}

# Also set for current session
$env:PATH = "$binPath;" + $env:PATH

Write-Host "Current PATH updated for this session."
Write-Host ""
Write-Host "Now testing if DLL can be loaded..."

# Test loading
Add-Type -MemberDefinition @"
[DllImport("kernel32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
public static extern IntPtr LoadLibrary(string lpFileName);
"@ -Name "Kernel32" -Namespace "Win32" -PassThru

$tk = "$binPath\TKernel.dll"
$h = [Win32.Kernel32]::LoadLibrary($tk)
$err = [System.Runtime.InteropServices.Marshal]::GetLastWin32Error()
if ($h -ne [IntPtr]::Zero) {
    Write-Host "SUCCESS! TKernel.dll loaded"
    [Win32.Kernel32]::FreeLibrary($h) | Out-Null
} else {
    Write-Host "Failed. Error code: $err"
}

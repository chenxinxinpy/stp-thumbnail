# Simple DLL loading test
Add-Type -Namespace Win32 -Name NativeMethods -MemberDefinition @"
[DllImport("kernel32.dll")]
public static extern IntPtr LoadLibrary(string lpFileName);
[DllImport("kernel32.dll")]
public static extern bool FreeLibrary(IntPtr hModule);
[DllImport("kernel32.dll")]
public static extern IntPtr GetProcAddress(IntPtr hModule, string lpProcName);
"@

$h = [Win32.NativeMethods]::LoadLibrary("C:\Users\cxxyt\project\stpyulan\bin\STPThumbnailHandler.dll")
if ($h -ne [IntPtr]::Zero) {
    Write-Host "DLL loaded successfully"
    $funcs = @("DllGetClassObject", "DllCanUnloadNow")
    foreach ($f in $funcs) {
        $p = [Win32.NativeMethods]::GetProcAddress($h, $f)
        Write-Host "  $f : $(if($p -ne [IntPtr]::Zero){'OK'}else{'MISSING'})"
    }
    [Win32.NativeMethods]::FreeLibrary($h) | Out-Null
} else {
    Write-Host "DLL failed to load"
}

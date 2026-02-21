$dll = "C:\Users\cxxyt\project\stpyulan\bin\STPThumbnailHandler.dll"

# Get DLL exports using Get-Item and .NET reflection
try {
    $asm = [System.Reflection.Assembly]::LoadFile($dll)
    Write-Host "Assembly loaded: $($asm.FullName)"
} catch {
    Write-Host "Error: $($_.Exception.Message)"
}

# Try to get the native DLL exports via P/Invoke
Add-Type -MemberDefinition @"
[DllImport("kernel32.dll")]
public static extern IntPtr LoadLibrary(string dllPath);

[DllImport("kernel32.dll")]
public static extern IntPtr GetProcAddress(IntPtr hModule, string procedureName);

[DllImport("kernel32.dll")]
public static extern bool FreeLibrary(IntPtr hModule);
"@ -Name "Win32" -Namespace "PInvoke" -PassThru

$hLib = [PInvoke.Win32]::LoadLibrary($dll)
if ($hLib -ne [IntPtr]::Zero) {
    Write-Host "DLL loaded successfully"
    
    @("DllGetClassObject", "DllCanUnloadNow", "DllRegisterServer", "DllUnregisterServer") | ForEach-Object {
        $procAddr = [PInvoke.Win32]::GetProcAddress($hLib, $_)
        if ($procAddr -ne [IntPtr]::Zero) {
            Write-Host "  $_ found at $procAddr"
        } else {
            Write-Host "  $_ NOT FOUND"
        }
    }
    
    [PInvoke.Win32]::FreeLibrary($hLib) | Out-Null
} else {
    Write-Host "Failed to load DLL"
}

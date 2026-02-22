# Check HKCU registry
Write-Host "=== HKCU .stp handlers ==="
if (Test-Path "Registry::HKEY_CURRENT_USER\Software\Classes\.stp\shellex") {
    Get-ChildItem "Registry::HKEY_CURRENT_USER\Software\Classes\.stp\shellex" | ForEach-Object {
        $guid = $_.PSChildName
        $handler = (Get-ItemProperty "Registry::HKEY_CURRENT_USER\Software\Classes\.stp\shellex\$guid" -Name "(Default)" -ErrorAction SilentlyContinue)."(Default)"
        Write-Host "  $guid -> $handler"
    }
} else {
    Write-Host "  (none in HKCU)"
}

# Delete the bad handler from HKLM
Write-Host ""
Write-Host "Trying to delete bad handler from HKLM..."

# Try using reg command
$regCmd = "reg delete `"HKEY_CLASSES_ROOT\.stp\shellex\{8895b1c6-b41f-4c1c-a562-0d564250836f}`" /f"
Write-Host "Running: $regCmd"
cmd /c $regCmd 2>&1 | ForEach-Object { Write-Host $_ }

# Verify
Write-Host ""
Write-Host "After deletion:"
reg query "HKEY_CLASSES_ROOT\.stp\shellex" 2>&1 | ForEach-Object { Write-Host $_ }

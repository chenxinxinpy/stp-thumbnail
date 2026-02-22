# List all thumbnail handlers for .stp
Write-Host "Thumbnail handlers for .stp files:"
Get-ChildItem "Registry::HKEY_CLASSES_ROOT\.stp\shellex" | ForEach-Object {
    $guid = $_.PSChildName
    $handler = (Get-ItemProperty "Registry::HKEY_CLASSES_ROOT\.stp\shellex\$guid" -Name "(Default)" -ErrorAction SilentlyContinue)."(Default)"
    Write-Host "  $guid -> $handler"
}

# Remove the first handler (might be broken)
$badGuid = "{8895b1c6-b41f-4c1c-a562-0d564250836f}"
try {
    Remove-Item "Registry::HKEY_CLASSES_ROOT\.stp\shellex\$badGuid" -Recurse -Force -ErrorAction Stop
    Write-Host "Removed: $badGuid"
} catch {
    Write-Host "Could not remove: $badGuid - $_"
}

Write-Host ""
Write-Host "Remaining handlers:"
Get-ChildItem "Registry::HKEY_CLASSES_ROOT\.stp\shellex" | ForEach-Object {
    $guid = $_.PSChildName
    $handler = (Get-ItemProperty "Registry::HKEY_CLASSES_ROOT\.stp\shellex\$guid" -Name "(Default)" -ErrorAction SilentlyContinue)."(Default)"
    Write-Host "  $guid -> $handler"
}

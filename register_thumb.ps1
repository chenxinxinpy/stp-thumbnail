$clsid = '{7ED05302-6A2E-4D9D-B8C8-4E4D7F1C5E3A}'
$thumbGuid = '{e357fccd-a995-4576-b01f-234630154e96}'

@('.stp', '.step') | ForEach-Object {
    $ext = $_
    New-Item -Path "HKCU:\Software\Classes\$ext\shellex\$thumbGuid" -Force | Out-Null
    Set-ItemProperty -Path "HKCU:\Software\Classes\$ext\shellex\$thumbGuid" -Name '(Default)' -Value $clsid
    
    New-Item -Path "HKCU:\Software\Classes\SystemFileAssociations\$ext\shellex\$thumbGuid" -Force | Out-Null
    Set-ItemProperty -Path "HKCU:\Software\Classes\SystemFileAssociations\$ext\shellex\$thumbGuid" -Name '(Default)' -Value $clsid
}

Write-Host "Registration complete!"

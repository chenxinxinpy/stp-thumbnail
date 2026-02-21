Get-WinEvent -FilterHashtable @{LogName='Application';Level=2} -MaxEvents 50 -ErrorAction SilentlyContinue | 
    Where-Object { $_.Message -match 'STPThumbnailHandler|stp|COM|thumbnail|7ED05302' } | 
    Select-Object TimeCreated, Message | Format-List

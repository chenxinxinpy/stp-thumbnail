# Check event log for DLL loading errors
Get-WinEvent -FilterHashtable @{LogName='Application';Level=2} -MaxEvents 30 -ErrorAction SilentlyContinue | 
    Where-Object { $_.Message -match 'STPThumbnail|7ED05302|module|Could not|DLL' } | 
    Select-Object TimeCreated, Message | Format-List

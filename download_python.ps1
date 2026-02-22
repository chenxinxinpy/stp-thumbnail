Write-Host "Downloading Python 3.12..."
$url = "https://www.python.org/ftp/python/3.12.8/python-3.12.8-amd64.exe"
$output = "C:\Users\cxxyt\project\stpyulan\python-3.12.exe"
Invoke-WebRequest -Uri $url -OutFile $output -UseBasicParsing
Write-Host "Download complete"

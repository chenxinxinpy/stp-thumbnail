# STP Thumbnail Handler Installer
# Version 1.0
# Run as Administrator

param(
    [switch]$Uninstall,
    [switch]$NoDependencies,
    [string]$InstallPath = "$env:ProgramFiles\STP Thumbnail Handler"
)

$ErrorActionPreference = "Stop"
$script:IsElevated = ([Security.Principal.WindowsPrincipal] [Security.Principal.WindowsIdentity]::GetCurrent()).IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)

if (-not $script:IsElevated) {
    Write-Host "This installer requires Administrator privileges." -ForegroundColor Red
    Write-Host "Please run as Administrator and try again." -ForegroundColor Yellow
    exit 1
}

$AppName = "STP Thumbnail Handler"
$AppVersion = "1.0"
$CLSID = "{7ED05302-6A2E-4D9D-B8C8-4E4D7F1C5E3A}"
$ScriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path

function Write-Log {
    param([string]$Message, [string]$Level = "INFO")
    $timestamp = Get-Date -Format "yyyy-MM-dd HH:mm:ss"
    $color = switch ($Level) {
        "SUCCESS" { "Green" }
        "ERROR" { "Red" }
        "WARNING" { "Yellow" }
        default { "White" }
    }
    Write-Host "[$timestamp] [$Level] $Message" -ForegroundColor $color
}

function Test-VCRedistInstalled {
    $paths = @(
        "HKLM:\SOFTWARE\Microsoft\VisualStudio\14.0\VC\Runtimes\x64",
        "HKLM:\SOFTWARE\WOW6432Node\Microsoft\VisualStudio\14.0\VC\Runtimes\x64"
    )
    foreach ($path in $paths) {
        if (Test-Path $path) { return $true }
    }
    return $false
}

function Install-Dependencies {
    Write-Log "Checking dependencies..."
    
    # Check Python
    $pythonPath = "$env:ProgramFiles\Python312\python.exe"
    if (-not (Test-Path $pythonPath)) {
        Write-Log "Python 3.12 not found. Installing..." "WARNING"
        if (Test-Path "$ScriptDir\python-3.12.exe") {
            Start-Process -FilePath "$ScriptDir\python-3.12.exe" -ArgumentList "/quiet InstallAllUsers=1 PrependPath=1" -Wait -NoNewWindow
            Write-Log "Python installed successfully" "SUCCESS"
        } else {
            Write-Log "Python installer not found. Please install Python 3.12 manually." "ERROR"
        }
    } else {
        Write-Log "Python 3.12 already installed" "SUCCESS"
    }
    
    # Check stl-thumb
    $stlThumbPath = "$env:ProgramFiles\stl-thumb\stl-thumb.exe"
    if (-not (Test-Path $stlThumbPath)) {
        Write-Log "stl-thumb not found. Installing..." "WARNING"
        if (Test-Path "$ScriptDir\stl-thumb-setup.exe") {
            Start-Process -FilePath "$ScriptDir\stl-thumb-setup.exe" -ArgumentList "/S" -Wait -NoNewWindow
            Write-Log "stl-thumb installed successfully" "SUCCESS"
        } else {
            Write-Log "stl-thumb installer not found. Please install stl-thumb manually." "ERROR"
        }
    } else {
        Write-Log "stl-thumb already installed" "SUCCESS"
    }
    
    # Check VC++ Redist
    if (-not (Test-VCRedistInstalled)) {
        Write-Log "Visual C++ Runtime not found. Installing..." "WARNING"
        if (Test-Path "$ScriptDir\vc_redist_2019.exe") {
            Start-Process -FilePath "$ScriptDir\vc_redist_2019.exe" -ArgumentList "/install /quiet /norestart" -Wait -NoNewWindow
            Write-Log "VC++ Runtime installed successfully" "SUCCESS"
        } else {
            Write-Log "VC++ Runtime installer not found." "ERROR"
        }
    } else {
        Write-Log "Visual C++ Runtime already installed" "SUCCESS"
    }
}

function Register-ShellExtension {
    Write-Log "Registering shell extension..."
    
    # Register .stp file type
    $stpKey = "HKCR:\.stp"
    if (-not (Test-Path $stpKey)) {
        New-Item -Path $stpKey -Force | Out-Null
    }
    Set-ItemProperty -Path $stpKey -Name "(Default)" -Value "StepFile"
    
    # Register StepFile
    $stepFileKey = "HKCR:\StepFile"
    if (-not (Test-Path $stepFileKey)) {
        New-Item -Path $stepFileKey -Force | Out-Null
    }
    Set-ItemProperty -Path $stepFileKey -Name "(Default)" -Value "STEP File"
    
    # Set default icon
    $iconKey = "HKCR:\StepFile\DefaultIcon"
    if (-not (Test-Path $iconKey)) {
        New-Item -Path $iconKey -Force | Out-Null
    }
    Set-ItemProperty -Path $iconKey -Name "(Default)" -Value "$InstallPath\STPThumbnailHandler.dll,0"
    
    # Register CLSID
    $clsidKey = "HKCR:\CLSID\$CLSID"
    if (-not (Test-Path $clsidKey)) {
        New-Item -Path $clsidKey -Force | Out-Null
    }
    Set-ItemProperty -Path $clsidKey -Name "(Default)" -Value "STP Thumbnail Provider"
    
    # Register InprocServer32
    $inprocKey = "HKCR:\CLSID\$CLSID\InprocServer32"
    if (-not (Test-Path $inprocKey)) {
        New-Item -Path $inprocKey -Force | Out-Null
    }
    Set-ItemProperty -Path $inprocKey -Name "(Default)" -Value "$InstallPath\STPThumbnailHandler.dll"
    Set-ItemProperty -Path $inprocKey -Name "ThreadingModel" -Value "Apartment"
    
    # Set thumbnail handler
    $thumbKey = "HKCR:\StepFile\ShellEx\{e357fccd-a995-4576-b01f-234630154e96}"
    if (-not (Test-Path $thumbKey)) {
        New-Item -Path $thumbKey -Force | Out-Null
    }
    Set-ItemProperty -Path $thumbKey -Name "(Default)" -Value $CLSID
    
    Write-Log "Shell extension registered successfully" "SUCCESS"
}

function Unregister-ShellExtension {
    Write-Log "Unregistering shell extension..."
    
    # Unregister DLL
    $dllPath = "$InstallPath\STPThumbnailHandler.dll"
    if (Test-Path $dllPath) {
        Start-Process -FilePath "regsvr32.exe" -ArgumentList "/u /s `"$dllPath`"" -Wait -NoNewWindow -WindowStyle Hidden
    }
    
    # Remove registry keys
    $keysToRemove = @(
        "HKCR:\.stp",
        "HKCR:\StepFile",
        "HKCR:\CLSID\$CLSID"
    )
    
    foreach ($key in $keysToRemove) {
        if (Test-Path $key) {
            Remove-Item -Path $key -Recurse -Force
        }
    }
    
    Write-Log "Shell extension unregistered" "SUCCESS"
}

function Install-Application {
    Write-Log "Installing $AppName v$AppVersion..." "WARNING"
    
    # Create install directory
    if (-not (Test-Path $InstallPath)) {
        New-Item -Path $InstallPath -ItemType Directory -Force | Out-Null
    }
    
    # Copy files
    Write-Log "Copying files..."
    $filesToCopy = @(
        "STPThumbnailHandler.dll",
        "step_thumbnail.py"
    )
    
    foreach ($file in $filesToCopy) {
        if (Test-Path "$ScriptDir\$file") {
            Copy-Item -Path "$ScriptDir\$file" -Destination $InstallPath -Force
            Write-Log "Copied: $file" "SUCCESS"
        }
    }
    
    # Install dependencies if needed
    if (-not $NoDependencies) {
        Install-Dependencies
    }
    
    # Register shell extension
    Register-ShellExtension
    
    # Refresh Windows Explorer
    Write-Log "Refreshing Windows Explorer..."
    Start-Process -FilePath "ie4uinit.exe" -ArgumentList "-show" -NoNewWindow -WindowStyle Hidden
    
    Write-Log "Installation completed successfully!" "SUCCESS"
    Write-Log "You can now view STEP file thumbnails in Windows Explorer." "INFO"
}

function Uninstall-Application {
    Write-Log "Uninstalling $AppName..." "WARNING"
    
    # Unregister shell extension
    Unregister-ShellExtension
    
    # Remove install directory
    if (Test-Path $InstallPath) {
        Remove-Item -Path $InstallPath -Recurse -Force
    }
    
    # Refresh Windows Explorer
    Write-Log "Refreshing Windows Explorer..."
    Start-Process -FilePath "ie4uinit.exe" -ArgumentList "-show" -NoNewWindow -WindowStyle Hidden
    
    Write-Log "Uninstallation completed successfully!" "SUCCESS"
}

# Main
Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  $AppName v$AppVersion" -ForegroundColor Cyan
Write-Host "  Installer" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

if ($Uninstall) {
    Uninstall-Application
} else {
    Install-Application
}

Write-Host ""
Write-Host "Press any key to exit..."
$null = $Host.UI.RawUI.ReadKey("NoEcho,IncludeKeyDown")

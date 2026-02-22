; STP Thumbnail Handler Installer Script
; Inno Setup Script
; Creates a professional Windows installer

#define MyAppName "STP Thumbnail Handler"
#define MyAppVersion "1.0"
#define MyAppPublisher "stpyulan"
#define MyAppURL "https://github.com/stpyulan"
#define MyAppExeName "STPThumbnailHandler.dll"

[Setup]
AppId={{7ED05302-6A2E-4D9D-B8C8-4E4D7F1C5E3A}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppPublisher={#MyAppPublisher}
AppPublisherURL={#MyAppURL}
DefaultDirName={autopf}\{#MyAppName}
DefaultGroupName={#MyAppName}
AllowNoIcons=yes
OutputDir=..\installer
OutputBaseFilename=STPThumbnailHandler_Setup_v{#MyAppVersion}
Compression=lzma2/ultra64
SolidCompression=yes
WizardStyle=modern
PrivilegesRequired=admin
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible

[Languages]
Name: "chinesesimplified"; MessagesFile: "compiler:Languages\ChineseSimplified.isl"
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"; Flags: unchecked
Name: "registerhandler"; Description: "Register STEP file thumbnail handler"; GroupDescription: "Installation options:"; Flags: checkedonce
Name: "refreshshell"; Description: "Refresh Windows Explorer after installation"; GroupDescription: "Installation options:"; Flags: checkedonce

[Files]
Source: "bin\STPThumbnailHandler.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "step_thumbnail.py"; DestDir: "{app}"; Flags: ignoreversion
Source: "stl-thumb-setup.exe"; DestDir: "{app}"; Flags: ignoreversion; Check: not FileExists(ExpandConstant('{pf}\stl-thumb\stl-thumb.exe'))
Source: "python-3.12.exe"; DestDir: "{app}"; Flags: ignoreversion; Check: not FileExists(ExpandConstant('{pf}\Python312\python.exe'))
Source: "vc_redist_2019.exe"; DestDir: "{app}"; Flags: ignoreversion; Check: not IsVCRedistInstalled

[Icons]
Name: "{group}\Uninstall {#MyAppName}"; Filename: "{uninstallexe}"
Name: "{commondesktop}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"; Tasks: desktopicon

[Run]
Filename: "{app}\python-3.12.exe"; Parameters: "/quiet InstallAllUsers=1 PrependPath=1"; StatusMsg: "Installing Python 3.12..."; Check: not FileExists(ExpandConstant('{pf}\Python312\python.exe')); Flags: skipifdoesntexist
Filename: "{app}\stl-thumb-setup.exe"; Parameters: "/S"; StatusMsg: "Installing stl-thumb..."; Check: not FileExists(ExpandConstant('{pf}\stl-thumb\stl-thumb.exe')); Flags: skipifdoesntexist
Filename: "{app}\vc_redist_2019.exe"; Parameters: "/install /quiet /norestart"; StatusMsg: "Installing Visual C++ Runtime..."; Check: not IsVCRedistInstalled; Flags: skipifdoesntexist
Filename: "regsvr32.exe"; Parameters: """{app}\STPThumbnailHandler.dll"""; StatusMsg: "Registering thumbnail handler..."; Flags: runhidden waituntilterminated; Tasks: registerhandler
Filename: "ie4uinit.exe"; Parameters: "-show"; StatusMsg: "Refreshing Windows Explorer..."; Flags: runhidden waituntilterminated; Tasks: refreshshell

[Registry]
; Register .stp file extension
Root: HKCR; Subkey: ".stp"; ValueType: string; ValueName: ""; ValueData: "StepFile"; Flags: uninsdeletevalue; Tasks: registerhandler
Root: HKCR; Subkey: "StepFile"; ValueType: string; ValueName: ""; ValueData: "STEP File"; Flags: uninsdeletekey; Tasks: registerhandler
Root: HKCR; Subkey: "StepFile\DefaultIcon"; ValueType: string; ValueName: ""; ValueData: "{app}\STPThumbnailHandler.dll,0"; Tasks: registerhandler
Root: HKCR; Subkey: "StepFile\shell"; ValueType: string; ValueName: ""; ValueData: "open"; Tasks: registerhandler
; Register thumbnail handler CLSID
Root: HKCR; Subkey: "CLSID\{7ED05302-6A2E-4D9D-B8C8-4E4D7F1C5E3A}"; ValueType: string; ValueName: ""; ValueData: "STP Thumbnail Provider"; Flags: uninsdeletekey; Tasks: registerhandler
Root: HKCR; Subkey: "CLSID\{7ED05302-6A2E-4D9D-B8C8-4E4D7F1C5E3A}\InprocServer32"; ValueType: string; ValueName: ""; ValueData: "{app}\STPThumbnailHandler.dll"; Flags: uninsdeletekey; Tasks: registerhandler
Root: HKCR; Subkey: "CLSID\{7ED05302-6A2E-4D9D-B8C8-4E4D7F1C5E3A}\InprocServer32"; ValueType: string; ValueName: "ThreadingModel"; ValueData: "Apartment"; Tasks: registerhandler
; Set thumbnail handler for .stp
Root: HKCR; Subkey: "StepFile\ShellEx\{e357fccd-a995-4576-b01f-234630154e96}"; ValueType: string; ValueName: ""; ValueData: "{7ED05302-6A2E-4D9D-B8C8-4E4D7F1C5E3A}"; Tasks: registerhandler

[UninstallRun]
Filename: "regsvr32.exe"; Parameters: "/u /s ""{app}\STPThumbnailHandler.dll"""; Flags: runhidden waituntilterminated; Tasks: registerhandler
Filename: "ie4uinit.exe"; Parameters: "-show"; Flags: runhidden waituntilterminated

[Code]
function IsVCRedistInstalled(): Boolean;
var
  ResultCode: Integer;
begin
  Result := False;
  if RegKeyExists(HKEY_LOCAL_MACHINE, 'SOFTWARE\Microsoft\VisualStudio\14.0\VC\Runtimes\x64') then
    Result := True;
  if RegKeyExists(HKEY_LOCAL_MACHINE, 'SOFTWARE\WOW6432Node\Microsoft\VisualStudio\14.0\VC\Runtimes\x64') then
    Result := True;
end;

function FileExists(FileName: String): Boolean;
begin
  Result := FileSearch(FileName, GetSourceDir()) <> '';
end;

procedure CurUninstallStepChanged(CurUninstallStep: TUninstallStep);
begin
  if CurUninstallStep = usPostUninstall then
  begin
    // Refresh shell after uninstall
    Exec('ie4uinit.exe', '-show', '', SW_HIDE, ewWaitUntilTerminated, ResultCode);
  end;
end;

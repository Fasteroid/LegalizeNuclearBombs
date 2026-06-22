#define AppName "Legalize Nuclear Bombs (shell extension)"
#define AppVersion "1.0"
#define AppPublisher "Fasteroid"
; Paste your CLSID here (with braces):
#define ClsId "{{28B9EBB3-C26E-427F-BC74-0945732F177E}}"

[Setup]
AppId={#ClsId}
AppName={#AppName}
AppVersion={#AppVersion}
AppPublisher={#AppPublisher}
DefaultDirName={autopf}\{#AppName}
OutputBaseFilename="LegalizeNuclearBombs"
Compression=lzma
SolidCompression=yes
; Require admin so we can write to HKLM and Program Files
PrivilegesRequired=admin
; Build the installer output next to this script
OutputDir=.

[Files]
; Adjust the source path to wherever your DLL builds
Source: "bin\x64\Release\LegalizeNuclearBombs.dll"; \
    DestDir: "{app}"; \
    Flags: ignoreversion

[Registry]
; COM server
Root: HKLM; \
    Subkey: "SOFTWARE\Classes\CLSID\{#ClsId}"; \
    ValueType: string; ValueData: "{#AppName}"; \
    Flags: uninsdeletekey

Root: HKLM; \
    Subkey: "SOFTWARE\Classes\CLSID\{#ClsId}\InprocServer32"; \
    ValueType: string; ValueData: "{app}\LegalizeNuclearBombs.dll"; \
    Flags: uninsdeletekey

Root: HKLM; \
    Subkey: "SOFTWARE\Classes\CLSID\{#ClsId}\InprocServer32"; \
    ValueName: "ThreadingModel"; \
    ValueType: string; ValueData: "Apartment"

Root: HKLM; \
    Subkey: "SOFTWARE\Classes\*\shell\LegalizeNuclearBombs"; \
    ValueType: string; ValueData: "Legalize Nuclear Bombs"; \
    Flags: uninsdeletekey
  
Root: HKLM; \
    Subkey: "SOFTWARE\Classes\*\shell\LegalizeNuclearBombs"; \
    ValueName: "Position"; \
    ValueType: string; \
    ValueData: "Bottom"

Root: HKLM; \
    Subkey: "SOFTWARE\Classes\*\shell\LegalizeNuclearBombs"; \
    ValueName: "ExplorerCommandHandler"; \
    ValueType: string; ValueData: "{#ClsId}"

; Optional icon (kept as requested)
; Root: HKLM; \
    ; Subkey: "SOFTWARE\Classes\*\shell\LegalizeNuclearBombs"; \
    ; ValueName: "Icon"; \
    ; ValueType: string; ValueData: "{app}\LegalizeNuclearBombs.dll,0"

[Code]
// Restart Explorer after install/uninstall so the shell reloads the extension
procedure RestartExplorer();
var
  ResultCode: Integer;
begin
  Exec('taskkill.exe', '/f /im explorer.exe', '', SW_HIDE, ewWaitUntilTerminated, ResultCode);
  Sleep(500);
  Exec(ExpandConstant('{sys}\..\explorer.exe'), '', ExpandConstant('{win}'), SW_SHOW, ewNoWait, ResultCode);
end;

procedure CurStepChanged(CurStep: TSetupStep);
begin
  if CurStep = ssDone then
    RestartExplorer();
end;

procedure CurUninstallStepChanged(CurUninstallStep: TUninstallStep);
begin
  if CurUninstallStep = usPostUninstall then
    RestartExplorer();
end;
; Inno Setup installer for Eddora (Mimora Team)
; Build with:
;   ISCC.exe /DAppVersion=1.3.0 /DStageDir=<abs stage> /DOutputDir=<abs dist> ^
;            /DIconPath=<abs eddora.ico> /DLicensePath=<abs LICENSE> packaging\windows\eddora.iss

#ifndef AppVersion
  #define AppVersion "1.3.0"
#endif
#ifndef VersionInfoVersion
  #define VersionInfoVersion "1.3.0.0"
#endif
#ifndef StageDir
  #define StageDir "..\..\build\stage"
#endif
#ifndef OutputDir
  #define OutputDir "..\..\dist"
#endif
#ifndef IconPath
  #define IconPath "..\..\resources\icons\eddora.ico"
#endif
#ifndef LicensePath
  #define LicensePath "..\..\LICENSE"
#endif

#define AppName "Eddora"
#define AppPublisher "Mimora Team"
#define AppURL "https://eddora.mimora.dev"
#define AppExeName "eddora.exe"

[Setup]
AppId={{7C6D2E4A-3D25-4A0E-9B3F-6D1C8A5F2E71}
AppName={#AppName}
AppVersion={#AppVersion}
AppVerName={#AppName} {#AppVersion}
AppPublisher={#AppPublisher}
AppPublisherURL={#AppURL}
AppSupportURL={#AppURL}
AppUpdatesURL={#AppURL}
AppCopyright=Copyright (c) 2026 Mimora Team. All rights reserved.
DefaultDirName={autopf}\{#AppName}
DefaultGroupName={#AppName}
DisableProgramGroupPage=yes
LicenseFile={#LicensePath}
OutputDir={#OutputDir}
OutputBaseFilename=Eddora-{#AppVersion}-windows-x64-setup
SetupIconFile={#IconPath}
UninstallDisplayIcon={app}\{#AppExeName}
Compression=lzma2/ultra64
SolidCompression=yes
WizardStyle=modern
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
PrivilegesRequired=lowest
PrivilegesRequiredOverridesAllowed=dialog
CloseApplications=yes
VersionInfoCompany={#AppPublisher}
VersionInfoDescription=Eddora Markdown Editor Installer
VersionInfoProductName={#AppName}
VersionInfoProductVersion={#AppVersion}
VersionInfoVersion={#VersionInfoVersion}

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"; Flags: unchecked

[Files]
Source: "{#StageDir}\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{autoprograms}\{#AppName}"; Filename: "{app}\{#AppExeName}"; IconFilename: "{app}\{#AppExeName}"
Name: "{autodesktop}\{#AppName}"; Filename: "{app}\{#AppExeName}"; IconFilename: "{app}\{#AppExeName}"; Tasks: desktopicon

[Run]
Filename: "{app}\{#AppExeName}"; Description: "{cm:LaunchProgram,{#AppName}}"; Flags: nowait postinstall skipifsilent

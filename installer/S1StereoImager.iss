#define AppName "S1 Stereo Imager"
#define AppVersion "1.0.0"

[Setup]
AppId={{A4F5B91A-4D67-4B17-9D8B-4A2C0C7E5F10}
AppName={#AppName}
AppVersion={#AppVersion}
AppPublisher=Independent Audio
DefaultDirName={autopf}\Common Files\VST3
DisableProgramGroupPage=yes
Uninstallable=yes
OutputDir=..\installer-output
OutputBaseFilename=S1-Stereo-Imager-Setup
ArchitecturesInstallIn64BitMode=x64
ArchitecturesAllowed=x64
Compression=lzma2
SolidCompression=yes
WizardStyle=modern

[Files]
Source: "{#PluginSource}\*"; DestDir: "{app}\S1 Stereo Imager.vst3"; Flags: recursesubdirs createallsubdirs

[Messages]
FinishedLabel=The S1 Stereo Imager VST3 has been installed. Restart your DAW and rescan plugins.

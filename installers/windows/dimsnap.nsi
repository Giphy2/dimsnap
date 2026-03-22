; DimSnap Windows Installer
!include "MUI2.nsh"
!include "FileFunc.nsh"

; Installer Information
Name "DimSnap"
OutFile "DimSnap-Setup.exe"
InstallDir "$PROGRAMFILES\DimSnap"
InstallDirRegKey HKLM "Software\DimSnap" "Install_Dir"
RequestExecutionLevel admin

; Modern UI Settings
!define MUI_ABORTWARNING
!define MUI_ICON "dimsnap.ico"
!define MUI_UNICON "dimsnap.ico"

; Pages
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_LICENSE "LICENSE.txt"
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH

!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES

; Languages
!insertmacro MUI_LANGUAGE "English"

; Installer Sections
Section "DimSnap (required)"
    SectionIn RO
    
    ; Set output path
    SetOutPath "$INSTDIR"
    
    ; Files to install
    File "..\..\build\dimsnap.exe"
    File "..\..\build\*.dll"
    File "dimsnap.ico"
    
    ; Create shortcuts
    CreateDirectory "$SMPROGRAMS\DimSnap"
    CreateShortCut "$SMPROGRAMS\DimSnap\DimSnap.lnk" "$INSTDIR\dimsnap.exe" "" "$INSTDIR\dimsnap.ico" 0
    CreateShortCut "$DESKTOP\DimSnap.lnk" "$INSTDIR\dimsnap.exe" "" "$INSTDIR\dimsnap.ico" 0
    
    ; Write registry
    WriteRegStr HKLM "Software\DimSnap" "Install_Dir" "$INSTDIR"
    WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\DimSnap" \
                    "DisplayName" "DimSnap"
    WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\DimSnap" \
                    "UninstallString" '"$INSTDIR\uninstall.exe"'
    WriteRegDWORD HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\DimSnap" \
                    "NoModify" 1
    WriteRegDWORD HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\DimSnap" \
                    "NoRepair" 1
    
    ; Create uninstaller
    WriteUninstaller "$INSTDIR\uninstall.exe"
SectionEnd

; Uninstaller
Section "Uninstall"
    ; Remove files
    Delete "$INSTDIR\dimsnap.exe"
    Delete "$INSTDIR\*.dll"
    Delete "$INSTDIR\uninstall.exe"
    Delete "$INSTDIR\dimsnap.ico"
    RMDir "$INSTDIR"
    
    ; Remove shortcuts
    Delete "$SMPROGRAMS\DimSnap\*.lnk"
    RMDir "$SMPROGRAMS\DimSnap"
    Delete "$DESKTOP\DimSnap.lnk"
    
    ; Remove registry
    DeleteRegKey HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\DimSnap"
    DeleteRegKey HKLM "Software\DimSnap"
SectionEnd

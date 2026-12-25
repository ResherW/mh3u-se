Unicode true

!include "MUI2.nsh"

!ifndef VERSION
  !define VERSION "1.3.0"
!endif
!ifndef PKG_DIR
  !define PKG_DIR "dist\MH3U-Save-Editor-zh-CN-win64"
!endif
!ifndef OUTFILE
  !define OUTFILE "dist\MH3U-Save-Editor-zh-CN-Setup.exe"
!endif

Name "MH3U 存档编辑器 v${VERSION} (简体中文)"
OutFile "${OUTFILE}"
InstallDir "$PROGRAMFILES64\MH3U Save Editor"
InstallDirRegKey HKLM "Software\MH3USaveEditorZh" "Install_Dir"
RequestExecutionLevel admin
ShowInstDetails show
ShowUninstDetails show

!define MUI_ABORTWARNING
!define MUI_FINISHPAGE_RUN "$INSTDIR\MH3U Save Editor GUI.exe"
!define MUI_FINISHPAGE_RUN_TEXT "立即运行 MH3U 存档编辑器"
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH

!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES

!insertmacro MUI_LANGUAGE "SimpChinese"

Section "MH3U 存档编辑器" SecMain
  SectionIn RO
  SetOutPath "$INSTDIR"
  File /r "${PKG_DIR}\*.*"

  WriteRegStr HKLM "Software\MH3USaveEditorZh" "Install_Dir" "$INSTDIR"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\MH3USaveEditorZh" "DisplayName" "MH3U 存档编辑器 (简体中文)"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\MH3USaveEditorZh" "DisplayVersion" "${VERSION}"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\MH3USaveEditorZh" "Publisher" "Resher (本地化基于 gocario/mh3u-se)"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\MH3USaveEditorZh" "DisplayIcon" "$INSTDIR\MH3U Save Editor GUI.exe"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\MH3USaveEditorZh" "UninstallString" '"$INSTDIR\Uninstall.exe"'
  WriteRegDWORD HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\MH3USaveEditorZh" "NoModify" 1
  WriteRegDWORD HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\MH3USaveEditorZh" "NoRepair" 1
  WriteUninstaller "$INSTDIR\Uninstall.exe"

  CreateDirectory "$SMPROGRAMS\MH3U 存档编辑器"
  CreateShortcut "$SMPROGRAMS\MH3U 存档编辑器\MH3U 存档编辑器.lnk" "$INSTDIR\MH3U Save Editor GUI.exe"
  CreateShortcut "$SMPROGRAMS\MH3U 存档编辑器\卸载 MH3U 存档编辑器.lnk" "$INSTDIR\Uninstall.exe"
  CreateShortcut "$DESKTOP\MH3U 存档编辑器.lnk" "$INSTDIR\MH3U Save Editor GUI.exe"
SectionEnd

Section "Uninstall"
  Delete "$DESKTOP\MH3U 存档编辑器.lnk"
  Delete "$SMPROGRAMS\MH3U 存档编辑器\MH3U 存档编辑器.lnk"
  Delete "$SMPROGRAMS\MH3U 存档编辑器\卸载 MH3U 存档编辑器.lnk"
  RMDir "$SMPROGRAMS\MH3U 存档编辑器"

  RMDir /r "$INSTDIR"

  DeleteRegKey HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\MH3USaveEditorZh"
  DeleteRegKey HKLM "Software\MH3USaveEditorZh"
SectionEnd

Unicode true

!include "MUI2.nsh"

!ifndef VERSION
  !define VERSION "1.5.1"
!endif
!ifndef ARCH_LABEL
  !define ARCH_LABEL "x64"
!endif
!ifndef PKG_DIR
  !define PKG_DIR "dist/MH3U-Save-Editor-zh-CN-win64"
!endif
!ifndef OUTFILE
  !define OUTFILE "dist/MH3U-Save-Editor-zh-CN-Setup.exe"
!endif

!if "${ARCH_LABEL}" == "ARM64"
  !define INSTALL_SUBDIR "MH3U Save Editor ARM64"
  !define SHORTCUT_NAME "MH3U 存档编辑器 (ARM64)"
  !define START_MENU_DIR "MH3U 存档编辑器 (ARM64)"
  !define REG_KEY "MH3USaveEditorZhArm64"
  !define DISPLAY_NAME "MH3U 存档编辑器 (简体中文, ARM64)"
!else
  !define INSTALL_SUBDIR "MH3U Save Editor"
  !define SHORTCUT_NAME "MH3U 存档编辑器"
  !define START_MENU_DIR "MH3U 存档编辑器"
  !define REG_KEY "MH3USaveEditorZh"
  !define DISPLAY_NAME "MH3U 存档编辑器 (简体中文, x64)"
!endif

Name "${DISPLAY_NAME} v${VERSION}"
OutFile "${OUTFILE}"
InstallDir "$PROGRAMFILES64\${INSTALL_SUBDIR}"
InstallDirRegKey HKLM "Software\${REG_KEY}" "Install_Dir"
RequestExecutionLevel admin
ShowInstDetails show
ShowUninstDetails show

VIProductVersion "${VERSION}.0"
VIAddVersionKey "ProductName" "MH3U Save Editor"
VIAddVersionKey "CompanyName" "Resher"
VIAddVersionKey "FileDescription" "MH3U 存档编辑器安装程序 (${ARCH_LABEL})"
VIAddVersionKey "FileVersion" "${VERSION}.0"
VIAddVersionKey "ProductVersion" "${VERSION}"
VIAddVersionKey "LegalCopyright" "Original: gocario (GPL-3.0-or-later); Simplified Chinese localization & macOS/Windows builds: Resher (2026)"
VIAddVersionKey "Comments" "Original project: https://github.com/gocario/mh3u-se | Localized repositories: https://gitea.resher.top/Resher/mh3u-se | https://github.com/ResherW/mh3u-se"

!define MUI_ICON "icons/app.ico"
!define MUI_UNICON "icons/app.ico"
!define MUI_ABORTWARNING
!define MUI_FINISHPAGE_RUN "$INSTDIR\MH3U Save Editor GUI.exe"
!define MUI_FINISHPAGE_RUN_TEXT "立即运行 MH3U 存档编辑器 (${ARCH_LABEL})"
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH

!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES

!insertmacro MUI_LANGUAGE "SimpChinese"

Section "MH3U 存档编辑器 (${ARCH_LABEL})" SecMain
  SectionIn RO
  SetRegView 64
  SetOutPath "$INSTDIR"
  File /r "${PKG_DIR}\*.*"

  WriteRegStr HKLM "Software\${REG_KEY}" "Install_Dir" "$INSTDIR"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\${REG_KEY}" "DisplayName" "${DISPLAY_NAME}"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\${REG_KEY}" "DisplayVersion" "${VERSION}"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\${REG_KEY}" "Publisher" "Resher (本地化基于 gocario/mh3u-se)"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\${REG_KEY}" "DisplayIcon" "$INSTDIR\MH3U Save Editor GUI.exe"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\${REG_KEY}" "UninstallString" '"$INSTDIR\Uninstall.exe"'
  WriteRegDWORD HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\${REG_KEY}" "NoModify" 1
  WriteRegDWORD HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\${REG_KEY}" "NoRepair" 1
  WriteUninstaller "$INSTDIR\Uninstall.exe"

  CreateDirectory "$SMPROGRAMS\${START_MENU_DIR}"
  CreateShortcut "$SMPROGRAMS\${START_MENU_DIR}\${SHORTCUT_NAME}.lnk" "$INSTDIR\MH3U Save Editor GUI.exe"
  CreateShortcut "$SMPROGRAMS\${START_MENU_DIR}\卸载 MH3U 存档编辑器.lnk" "$INSTDIR\Uninstall.exe"
  CreateShortcut "$DESKTOP\${SHORTCUT_NAME}.lnk" "$INSTDIR\MH3U Save Editor GUI.exe"
SectionEnd

Section "Uninstall"
  SetRegView 64
  Delete "$DESKTOP\${SHORTCUT_NAME}.lnk"
  Delete "$SMPROGRAMS\${START_MENU_DIR}\${SHORTCUT_NAME}.lnk"
  Delete "$SMPROGRAMS\${START_MENU_DIR}\卸载 MH3U 存档编辑器.lnk"
  RMDir "$SMPROGRAMS\${START_MENU_DIR}"

  RMDir /r "$INSTDIR"

  DeleteRegKey HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\${REG_KEY}"
  DeleteRegKey HKLM "Software\${REG_KEY}"
SectionEnd

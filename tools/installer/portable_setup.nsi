Unicode true
SetCompressor /SOLID lzma
RequestExecutionLevel user

!include "MUI2.nsh"
!include "LogicLib.nsh"
!include "Sections.nsh"

!ifndef APP_NAME
  !error "APP_NAME is required"
!endif
!ifndef APP_DISPLAY_NAME
  !error "APP_DISPLAY_NAME is required"
!endif
!ifndef PROJECT_NAME
  !error "PROJECT_NAME is required"
!endif
!ifndef APP_VERSION
  !error "APP_VERSION is required"
!endif
!ifndef NSIS_PRODUCT_VERSION
  !error "NSIS_PRODUCT_VERSION is required"
!endif
!ifndef APP_ARCH
  !error "APP_ARCH is required"
!endif
!ifndef EXE_NAME
  !error "EXE_NAME is required"
!endif
!ifndef SOURCE_DIR
  !error "SOURCE_DIR is required"
!endif
!ifndef OUT_FILE
  !error "OUT_FILE is required"
!endif

!define REG_ROOT "Software\Microsoft\Windows\CurrentVersion\Uninstall\${APP_NAME}"
!define APP_REG_ROOT "Software\${APP_NAME}"

; Optional per-user file association. Pass /DFILE_ASSOC_EXT=.ext (and
; optionally /DFILE_ASSOC_PROGID=...) to register it; empty by default.
!ifndef FILE_ASSOC_EXT
  !define FILE_ASSOC_EXT ""
!endif
!ifndef FILE_ASSOC_PROGID
  !if "${FILE_ASSOC_EXT}" == ""
    !define FILE_ASSOC_PROGID ""
  !else
    !define FILE_ASSOC_PROGID "${APP_NAME}${FILE_ASSOC_EXT}"
  !endif
!endif

Name "${APP_DISPLAY_NAME}"
OutFile "${OUT_FILE}"
InstallDir "$LOCALAPPDATA\Programs\${APP_DISPLAY_NAME}"
InstallDirRegKey HKCU "${APP_REG_ROOT}" "InstallDir"

VIProductVersion "${NSIS_PRODUCT_VERSION}"
VIAddVersionKey /LANG=1033 "ProductName" "${APP_DISPLAY_NAME}"
VIAddVersionKey /LANG=1033 "ProductVersion" "${APP_VERSION}"
VIAddVersionKey /LANG=1033 "FileDescription" "${APP_DISPLAY_NAME} Setup"
VIAddVersionKey /LANG=1033 "FileVersion" "${APP_VERSION}"
VIAddVersionKey /LANG=1033 "LegalCopyright" "${APP_DISPLAY_NAME}"

!define MUI_ABORTWARNING
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_COMPONENTS
!insertmacro MUI_PAGE_INSTFILES
!define MUI_FINISHPAGE_RUN "$INSTDIR\${EXE_NAME}"
!define MUI_FINISHPAGE_RUN_TEXT "Run ${APP_DISPLAY_NAME}"
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_LANGUAGE "English"

Function EnsureAppNotRunning
  check_running:
  nsExec::ExecToStack 'cmd /C tasklist /FI "IMAGENAME eq ${EXE_NAME}" /NH | find /I "${EXE_NAME}" >NUL'
  Pop $0
  Pop $1
  ${If} $0 != 0
    Goto done
  ${EndIf}
  MessageBox MB_RETRYCANCEL|MB_ICONEXCLAMATION "${APP_DISPLAY_NAME} is running. Close it before continuing." IDRETRY check_running IDCANCEL cancel
  cancel:
  Abort
  done:
FunctionEnd

Function un.EnsureAppNotRunning
  check_running:
  nsExec::ExecToStack 'cmd /C tasklist /FI "IMAGENAME eq ${EXE_NAME}" /NH | find /I "${EXE_NAME}" >NUL'
  Pop $0
  Pop $1
  ${If} $0 != 0
    Goto done
  ${EndIf}
  MessageBox MB_RETRYCANCEL|MB_ICONEXCLAMATION "${APP_DISPLAY_NAME} is running. Close it before uninstalling." IDRETRY check_running IDCANCEL cancel
  cancel:
  Abort
  done:
FunctionEnd

Function IsVcRuntimeInstalled
  StrCpy $0 0
  ${If} "${APP_ARCH}" == "x64"
    SetRegView 64
    ReadRegDWORD $1 HKLM "SOFTWARE\Microsoft\VisualStudio\14.0\VC\Runtimes\x64" "Installed"
    SetRegView lastused
  ${Else}
    SetRegView 32
    ReadRegDWORD $1 HKLM "SOFTWARE\Microsoft\VisualStudio\14.0\VC\Runtimes\x86" "Installed"
    SetRegView lastused
  ${EndIf}
  ${If} $1 == 1
    StrCpy $0 1
  ${EndIf}
FunctionEnd

Function EnsureVcRuntime
  Call IsVcRuntimeInstalled
  ${If} $0 == 1
    Goto done
  ${EndIf}

  ${IfNot} ${FileExists} "$INSTDIR\vc_redist.${APP_ARCH}.exe"
    MessageBox MB_OK|MB_ICONEXCLAMATION "Microsoft Visual C++ Runtime was not detected. ${APP_DISPLAY_NAME} may not start on this computer."
    Goto done
  ${EndIf}

  MessageBox MB_YESNO|MB_ICONQUESTION "Microsoft Visual C++ Runtime was not detected. Install it now? This may show a Windows permission prompt." IDYES install IDNO skipped
  install:
  ExecWait '"$INSTDIR\vc_redist.${APP_ARCH}.exe" /install /passive /norestart' $2
  ${If} $2 != 0
    MessageBox MB_OK|MB_ICONEXCLAMATION "Microsoft Visual C++ Runtime installer exited with code $2. ${APP_DISPLAY_NAME} may not start until the runtime is installed."
  ${EndIf}
  Goto done
  skipped:
  MessageBox MB_OK|MB_ICONINFORMATION "Microsoft Visual C++ Runtime installation was skipped. ${APP_DISPLAY_NAME} may not start until the runtime is installed."
  done:
FunctionEnd

Section "!Install" SecInstall
  SectionIn RO
  Call EnsureAppNotRunning

  ${If} ${FileExists} "$INSTDIR\.${APP_NAME}-portable-install"
    RMDir /r "$INSTDIR"
  ${EndIf}

  SetOutPath "$INSTDIR"
  File /r "${SOURCE_DIR}\*"
  Call EnsureVcRuntime

  FileOpen $0 "$INSTDIR\.${APP_NAME}-portable-install" w
  FileWrite $0 "${APP_NAME} ${APP_VERSION} ${APP_ARCH}"
  FileClose $0

  WriteUninstaller "$INSTDIR\Uninstall.exe"

  CreateDirectory "$SMPROGRAMS\${APP_DISPLAY_NAME}"
  CreateShortcut "$SMPROGRAMS\${APP_DISPLAY_NAME}\${APP_DISPLAY_NAME}.lnk" "$INSTDIR\${EXE_NAME}"
  CreateShortcut "$SMPROGRAMS\${APP_DISPLAY_NAME}\Uninstall ${APP_DISPLAY_NAME}.lnk" "$INSTDIR\Uninstall.exe"

  WriteRegStr HKCU "${APP_REG_ROOT}" "InstallDir" "$INSTDIR"
  WriteRegStr HKCU "${REG_ROOT}" "DisplayName" "${APP_DISPLAY_NAME}"
  WriteRegStr HKCU "${REG_ROOT}" "DisplayVersion" "${APP_VERSION}"
  WriteRegStr HKCU "${REG_ROOT}" "DisplayIcon" "$INSTDIR\${EXE_NAME}"
  WriteRegStr HKCU "${REG_ROOT}" "InstallLocation" "$INSTDIR"
  WriteRegStr HKCU "${REG_ROOT}" "Publisher" "${APP_DISPLAY_NAME}"
  WriteRegStr HKCU "${REG_ROOT}" "UninstallString" "$\"$INSTDIR\Uninstall.exe$\""
  WriteRegDWORD HKCU "${REG_ROOT}" "NoModify" 1
  WriteRegDWORD HKCU "${REG_ROOT}" "NoRepair" 1

  ${If} "${FILE_ASSOC_EXT}" != ""
    WriteRegStr HKCU "Software\Classes\${FILE_ASSOC_EXT}" "" "${FILE_ASSOC_PROGID}"
    WriteRegStr HKCU "Software\Classes\${FILE_ASSOC_PROGID}" "" "${APP_DISPLAY_NAME} Project"
    WriteRegStr HKCU "Software\Classes\${FILE_ASSOC_PROGID}\DefaultIcon" "" "$INSTDIR\${EXE_NAME},0"
    WriteRegStr HKCU "Software\Classes\${FILE_ASSOC_PROGID}\shell\open\command" "" "$\"$INSTDIR\${EXE_NAME}$\" $\"%1$\""
  ${EndIf}
SectionEnd

Section "Desktop shortcut" SecDesktopShortcut
  CreateShortcut "$DESKTOP\${APP_DISPLAY_NAME}.lnk" "$INSTDIR\${EXE_NAME}"
SectionEnd

Section "Uninstall"
  Call un.EnsureAppNotRunning

  Delete "$DESKTOP\${APP_DISPLAY_NAME}.lnk"
  Delete "$SMPROGRAMS\${APP_DISPLAY_NAME}\${APP_DISPLAY_NAME}.lnk"
  Delete "$SMPROGRAMS\${APP_DISPLAY_NAME}\Uninstall ${APP_DISPLAY_NAME}.lnk"
  RMDir "$SMPROGRAMS\${APP_DISPLAY_NAME}"

  DeleteRegKey HKCU "${REG_ROOT}"
  DeleteRegKey HKCU "${APP_REG_ROOT}"

  ${If} "${FILE_ASSOC_EXT}" != ""
    ReadRegStr $0 HKCU "Software\Classes\${FILE_ASSOC_EXT}" ""
    ${If} $0 == "${FILE_ASSOC_PROGID}"
      DeleteRegKey HKCU "Software\Classes\${FILE_ASSOC_EXT}"
    ${EndIf}
    DeleteRegKey HKCU "Software\Classes\${FILE_ASSOC_PROGID}"
  ${EndIf}

  ${If} ${FileExists} "$INSTDIR\.${APP_NAME}-portable-install"
    RMDir /r "$INSTDIR"
  ${Else}
    Delete "$INSTDIR\Uninstall.exe"
    RMDir "$INSTDIR"
  ${EndIf}
SectionEnd

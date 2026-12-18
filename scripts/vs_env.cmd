@echo off
setlocal
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" (
    echo Install Visual Studio with Desktop development with C++.
    exit /b 1
)

set "OVERLAY_VS_ROOT="
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "OVERLAY_VS_ROOT=%%i"

if not defined OVERLAY_VS_ROOT (
    echo No Visual Studio installation with C++ tools was found.
    exit /b 1
)

call "%OVERLAY_VS_ROOT%\Common7\Tools\VsDevCmd.bat" -arch=x86 -host_arch=x64
if errorlevel 1 exit /b %errorlevel%
exit /b 0

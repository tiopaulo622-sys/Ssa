@echo off
setlocal
cd /d "%~dp0.." || exit /b 1

call scripts\vs_env.cmd
if errorlevel 1 exit /b 1

where fxc.exe >nul 2>nul
if errorlevel 1 (
    echo fxc.exe not found in PATH.
    exit /b 1
)

set "VS_SRC=echo_ui\shaders\menu_vs.hlsl"
set "PS_SRC=echo_ui\shaders\menu_ps.hlsl"
set "VS_OUT=echo_ui\shaders\menu_vs.h"
set "PS_OUT=echo_ui\shaders\menu_ps.h"

if not exist "%VS_SRC%" (
    echo Missing %VS_SRC%
    exit /b 1
)
if not exist "%PS_SRC%" (
    echo Missing %PS_SRC%
    exit /b 1
)

fxc.exe /nologo /O1 /Qstrip_debug /Qstrip_reflect /T vs_4_0 /E main /Vn mtaMenuVertexShader /Fh "%VS_OUT%" "%VS_SRC%"
if errorlevel 1 exit /b 1

fxc.exe /nologo /O1 /Qstrip_debug /Qstrip_reflect /T ps_4_0 /E main /Vn mtaMenuPixelShader /Fh "%PS_OUT%" "%PS_SRC%"
if errorlevel 1 exit /b 1

exit /b 0

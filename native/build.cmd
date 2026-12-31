@echo off
rem Builds a data-free template for the offline launcher,
rem or the exe path given as the first argument (test builds).
rem Needs Visual Studio (or Build Tools) with the C++ x64 tools.
setlocal
cd /d "%~dp0"
set "OUT=%~f1"
if not defined OUT set "OUT=%~dp0build\engine.exe"

set "PF86=%ProgramFiles(x86)%"
if not defined PF86 set "PF86=C:\Program Files (x86)"
set "VSWHERE=%PF86%\Microsoft Visual Studio\Installer\vswhere.exe"
set "VSDIR="
for /f "usebackq delims=" %%i in (`call "%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSDIR=%%i"
if not defined VSDIR (echo Visual Studio C++ tools not found & exit /b 1)
call "%VSDIR%\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1

if not exist build mkdir build
rc /nologo /fo build\munkiki.res res\munkiki.rc || exit /b 1
rem C4554: operator precedence written as in the original Java on purpose.
rem Manifest (asInvoker, Windows 10/11, DPI aware), Control Flow Guard and CET shadow stack: an ordinary,
rem well-formed modern Windows program, which keeps antivirus heuristics quiet.
cl /nologo /std:c++20 /O2 /MT /EHsc /W3 /wd4554 /utf-8 /guard:cf /DUNICODE /D_UNICODE /D_CRT_SECURE_NO_WARNINGS ^
   /Fobuild\ /Fe"%OUT%" src\game.cpp src\platform.cpp build\munkiki.res ^
   user32.lib gdi32.lib winmm.lib shell32.lib xinput.lib ^
   /link /Brepro /INCREMENTAL:NO /SUBSYSTEM:WINDOWS /GUARD:CF /CETCOMPAT /DYNAMICBASE /NXCOMPAT ^
   /MANIFEST:EMBED /MANIFESTUAC:NO /MANIFESTINPUT:res\munkiki.manifest || exit /b 1

echo.
echo Done: %OUT%

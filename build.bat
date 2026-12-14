@echo off
cd /d "%~dp0"
set "VSW=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
set "VS="
if not exist "%VSW%" goto missing
for /f "usebackq delims=" %%i in (`"%VSW%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VS=%%i"
if not defined VS goto missing
call "%VS%\VC\Auxiliary\Build\vcvars32.bat"
set SRC=main.cpp Canvas.cpp MyCanvas.cpp Geometry.cpp
cl /EHsc /DGLUT_DISABLE_ATEXIT_HACK %SRC% /Fe:p1.exe /link /SAFESEH:NO glut32.lib
if errorlevel 1 goto end
cl /EHsc /DBESTFIT /DGLUT_DISABLE_ATEXIT_HACK %SRC% /Fe:p2.exe /link /SAFESEH:NO glut32.lib
if errorlevel 1 goto end
echo BUILD OK: p1.exe and p2.exe are ready.
goto end
:missing
echo C++ compiler is NOT installed.
:end
pause

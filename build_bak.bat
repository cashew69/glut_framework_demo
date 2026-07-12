@echo off
setlocal

cd /d "%~dp0"

set "USER_VCPKG_ROOT=%VCPKG_ROOT%"

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if exist "%VSWHERE%" (
    for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VCVARS=%%i\VC\Auxiliary\Build\vcvars64.bat"
)

if not defined VCVARS for /f "usebackq tokens=*" %%i in (`dir /b /s /a-d "%ProgramFiles(x86)%\Microsoft Visual Studio\vcvars64.bat" 2^>nul`) do set "VCVARS=%%i"
if not defined VCVARS for /f "usebackq tokens=*" %%i in (`dir /b /s /a-d "%ProgramFiles%\Microsoft Visual Studio\vcvars64.bat" 2^>nul`) do set "VCVARS=%%i"

if not defined VCVARS (
    echo Could not find a Visual Studio C++ install ^(vcvars64.bat^).
    echo Install the "Desktop development with C++" workload and try again.
    exit /b 1
)

call "%VCVARS%" >nul

if defined USER_VCPKG_ROOT (
    set "VCPKG_ROOT=%USER_VCPKG_ROOT%"
) else (
    set "VCPKG_ROOT=%USERPROFILE%\vcpkg"
)

set "VCPKG_INC=%VCPKG_ROOT%\installed\x64-windows\include"
set "VCPKG_LIB=%VCPKG_ROOT%\installed\x64-windows\lib"
set "VCPKG_BIN=%VCPKG_ROOT%\installed\x64-windows\bin"

cl /nologo /W3 /I "%VCPKG_INC%" main.c land.c triangle.c rectangle.c rotate.c /Fe:platformer.exe /link /LIBPATH:"%VCPKG_LIB%" freeglut.lib opengl32.lib glu32.lib
if errorlevel 1 (
    echo Build failed.
    exit /b 1
)

del /q *.obj >nul 2>nul
copy /y "%VCPKG_BIN%\freeglut.dll" . >nul

echo Build complete - platformer.exe

endlocal

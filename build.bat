@echo off
rem build.bat - builds samp.dll (SA-MP 0.3.DL client) byte for byte identical to the official file
rem and checks its SHA-256.
rem
rem Needs on Windows: CMake 3.25 or newer, Ninja and Python 3. Visual Studio 2022 ships CMake and
rem Ninja ("C++ CMake tools for Windows"); they are found through vswhere when not on PATH.
rem The compiler (Visual C++ .NET 2003) and the DirectX and Windows SDKs are not included: put them
rem under toolchains\ as README.md describes.
rem
rem Output: dist\samp.dll
setlocal EnableExtensions
cd /d "%~dp0"

set "EXPECTED=bccdb297464bd382625635be25585df07a8fa6668bc0015650708e3eb4ffcd4b"
set "BUILD=build\vc71-cmake"

if not exist "toolchains\vs2003\bin\cl.exe" (echo Visual C++ .NET 2003 was not found in toolchains\vs2003. See README.md, "Requirements". & exit /b 1)
if not exist "toolchains\dxsdk-jun2010\Include\d3dx9.h" if not defined DXSDK_DIR (echo The DirectX SDK June 2010 was not found in toolchains\dxsdk-jun2010. See README.md, "Requirements". & exit /b 1)
if not exist "toolchains\dxsdk-apr2005\Lib\x86\dxguid.lib" (echo The DirectX SDK April 2005 was not found in toolchains\dxsdk-apr2005. See README.md, "Requirements". & exit /b 1)

where cmake >nul 2>nul || call :find_vs_tools
where ninja >nul 2>nul || call :find_vs_tools
where cmake >nul 2>nul || (echo CMake was not found. Install CMake 3.25+ or Visual Studio 2022 with "C++ CMake tools for Windows". & exit /b 1)
where ninja >nul 2>nul || (echo Ninja was not found. Install Ninja or Visual Studio 2022 with "C++ CMake tools for Windows". & exit /b 1)

set "PY="
where py >nul 2>nul && set "PY=py -3"
if not defined PY (where python >nul 2>nul && set "PY=python")
if not defined PY (echo Python 3 was not found. Install it from python.org and tick "Add python.exe to PATH". & exit /b 1)

set "NINJA="
for /f "delims=" %%n in ('where ninja') do if not defined NINJA set "NINJA=%%n"

echo === Configuring
cmake -S . -B "%BUILD%" -G Ninja --toolchain cmake\vc71-toolchain.cmake -DCMAKE_BUILD_TYPE=Release -DSAMP_PARITY_FILL=ON "-DCMAKE_MAKE_PROGRAM=%NINJA%" || goto :fail

echo === Building samp.dll
cmake --build "%BUILD%" --target samp_client_dll || goto :fail

rem The link-time header fields (time stamp, PDB GUID, Rich header, checksum). The build already runs
rem this when CMake finds Python; running it again is harmless.
%PY% -I tools\parity\stamp.py "%BUILD%\src\client\samp.dll" >nul || goto :fail

if not exist dist mkdir dist
copy /y "%BUILD%\src\client\samp.dll" dist\samp.dll >nul || goto :fail

set "HASH="
for /f "usebackq delims=" %%h in (`powershell -NoProfile -Command "(Get-FileHash -Algorithm SHA256 -LiteralPath 'dist\samp.dll').Hash.ToLower()"`) do set "HASH=%%h"
echo.
echo SHA-256  %HASH%
echo expected %EXPECTED%
if /i "%HASH%"=="%EXPECTED%" (
    echo OK: dist\samp.dll is byte for byte the official samp.dll 0.3.DL.
    exit /b 0
)
echo MISMATCH: dist\samp.dll differs from the official samp.dll.
exit /b 2

:find_vs_tools
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" exit /b 0
set "VSDIR="
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -products * -property installationPath`) do set "VSDIR=%%i"
if not defined VSDIR exit /b 0
set "PATH=%VSDIR%\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin;%VSDIR%\Common7\IDE\CommonExtensions\Microsoft\CMake\Ninja;%PATH%"
exit /b 0

:fail
echo.
echo Build failed.
exit /b 1

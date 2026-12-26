@echo off
rem build.bat - builds samp.dll (SA-MP 0.3.7-R5 client) byte for byte identical to the official file
rem and checks its SHA-256. The compiler and SDK files are checked before the build, and when
rem samp.dll is not identical it says what differs and why (tools\parity\check.py).
rem
rem Needs on Windows: CMake 3.25 or newer, Ninja and Python 3. Visual Studio 2022 ships CMake and
rem Ninja ("C++ CMake tools for Windows"); they are found through vswhere when not on PATH.
rem The compiler (Visual C++ .NET 2003) and the DirectX and Windows SDKs are not included: put them
rem under toolchains\ as README.md describes.
rem
rem Output: dist\samp.dll
setlocal EnableExtensions
cd /d "%~dp0"

set "EXPECTED=b72b5dbe725f81864ca3f78bc7063bda56cc05fc7188af822fa7a754432553a2"
set "BUILD=build\vc71-cmake"
set "SDK=10.0.26100.0"

if not exist "toolchains\vs2003\bin\cl.exe" (echo Visual C++ .NET 2003 was not found in toolchains\vs2003. See README.md, "Requirements". & exit /b 1)
if not exist "toolchains\dxsdk-apr2005\Include\d3dx9.h" (echo The DirectX SDK April 2005 was not found in toolchains\dxsdk-apr2005. See README.md, "Requirements". & exit /b 1)
if not exist "toolchains\dxsdk-apr2005\Lib\x86\dxguid.lib" (echo The DirectX SDK April 2005 was not found in toolchains\dxsdk-apr2005. See README.md, "Requirements". & exit /b 1)

set "SDK_OK="
if exist "%ProgramFiles(x86)%\Windows Kits\10\Include\%SDK%\um\windows.h" set "SDK_OK=1"
if exist "toolchains\winsdk\Include\%SDK%\um\windows.h" set "SDK_OK=1"
if exist "toolchains\winsdk\Include\%SDK%\um\windows.h" if not exist "toolchains\winsdk\bin\%SDK%\x86\rc.exe" (echo rc.exe was not found in toolchains\winsdk\bin\%SDK%\x86. See README.md, "Requirements". & exit /b 1)
if not defined SDK_OK call :warn_sdk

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

echo === Checking the compiler and SDK files
%PY% -I tools\parity\check.py tools "%BUILD%" || goto :fail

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
    echo OK: dist\samp.dll is byte for byte the official samp.dll 0.3.7-R5.
    exit /b 0
)
echo MISMATCH: dist\samp.dll differs from the official samp.dll.
echo.
%PY% -I tools\parity\check.py dll "%BUILD%" > dist\mismatch.txt
type dist\mismatch.txt
echo.
echo This report is saved in dist\mismatch.txt.
exit /b 2

:warn_sdk
echo WARNING: Windows SDK %SDK% was not found.
echo The build will use the newest Windows SDK installed, and samp.dll may not match the official file.
echo See README.md, "Requirements".
echo.
exit /b 0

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

# samp_clone: SA-MP 0.3.7-R5

A byte-for-byte rebuild of **samp.dll**, the SA-MP 0.3.7-R5 client, from C++ source code.

Built with the same compiler the original was built with, the output is identical
to the official `samp.dll`, every byte of all 1,204,224, including the PE header
and its checksum:

```
SHA-256  b72b5dbe725f81864ca3f78bc7063bda56cc05fc7188af822fa7a754432553a2
```

This is SA-MP **0.3.7-R5**. For SA-MP **0.3.DL**, open the
[main branch](https://github.com/K1X78/SampSourceClone/tree/main).

- **Never coded before?** Follow [Build it step by step](#build-it-step-by-step).
- **You know C++ and CMake?** Go to [For coders](#for-coders).

## Build it step by step

You need a Windows 10 or 11 PC. You don't need to know how to code. You download
some old Microsoft tools, put them in the right folders, and run one file.

Do the steps in order. Use the same folder names as here.

### Step 1: Get this project

1. Download [this project as a ZIP](https://github.com/K1X78/SampSourceClone/archive/refs/heads/samp-0.3.7-R5.zip).
2. Right-click the ZIP and choose **Extract All**.
3. Inside, find the folder `SampSourceClone-samp-0.3.7-R5` that has the file `build.bat` in it.
4. Move that folder to `C:\` and rename it to `samp`.

You now have the file `C:\samp\build.bat`.

### Step 2: Make the empty folders

1. Press the **Windows key**, type `cmd` and press **Enter**. A black window opens.
2. Copy these two lines, paste them in the black window and press **Enter**:

```
mkdir C:\samp\toolchains\vs2003
mkdir C:\samp\toolchains\dxsdk-apr2005\Lib\x86
```

### Step 3: Get the compiler (Visual C++ 2003)

1. Download [msvc7.0.tar.gz](https://github.com/OmniBlade/decomp.me/releases/download/msvcwin9x/msvc7.0.tar.gz).
   The name says 7.0, but the right version (13.10.3077) is inside.
2. Extract it. On Windows 11, right-click it and choose **Extract All**. On
   Windows 10, use [7-Zip](https://www.7-zip.org/) and extract two times: first
   the `.gz`, then the `.tar`.
3. Copy the folders `Bin` and `Include` into `C:\samp\toolchains\vs2003`. You don't need `MFC`.
4. Download [msvc71.zip](https://github.com/danpowell88/rvs-decomp-toolchain/releases/download/toolchain-1/msvc71.zip) and extract it.
5. Copy the folder `lib` into `C:\samp\toolchains\vs2003`.
6. Download these two files and put them in `C:\samp\toolchains\vs2003\Bin`:
   [msvcr71.dll](https://raw.githubusercontent.com/XetPy1030/Civ4Col/8a62b2c91ec7cc58ac900b62e782223d111ea4b7/msvcr71.dll) and
   [msvcp71.dll](https://raw.githubusercontent.com/XetPy1030/Civ4Col/8a62b2c91ec7cc58ac900b62e782223d111ea4b7/msvcp71.dll).
   The compiler can't start without them.

### Step 4: Get DirectX (April 2005)

1. Download [this ZIP](https://github.com/dashr9230/SA-MP/archive/44395b4a615356015573fac7ac17908646378caf.zip) and extract it.
   It is another project. You only need its DirectX files.
2. In it, open the folder `saco`, then `d3d9`.
3. Copy the folder `include` into `C:\samp\toolchains\dxsdk-apr2005`.
4. Copy the files `d3dx9.lib` and `dxguid.lib` into `C:\samp\toolchains\dxsdk-apr2005\Lib\x86`.
5. One file in this copy has a small change that you must undo. Open
   `C:\samp\toolchains\dxsdk-apr2005\include\multimon.h` with Notepad.
6. Press **Ctrl+F** and search for `#define GetSystemMetrics`. The line looks like this:

```
#define GetSystemMetrics    GetSystemMetrics
```

7. Add one `x`, so that it looks like this. Then save the file.

```
#define GetSystemMetrics    xGetSystemMetrics
```

### Step 5: Install the Windows SDK, version 10.0.26100.8249

**The last number, 8249, must be right.** Microsoft has many downloads that start
with 10.0.26100, and they all install into a folder with the same name,
`10.0.26100.0`. Don't take the newest one.

1. Open [Microsoft's Windows SDK page](https://learn.microsoft.com/en-us/windows/apps/windows-sdk/downloads).
2. Find the table with the 26100 versions.
3. Find the row **Windows SDK for Windows 11 (10.0.26100.8249)**, April 2026, and
   click **Installer** in that row.
4. Run the file you downloaded. Keep everything ticked and install it.

Do you already have a Windows SDK? Open **Settings > Apps > Installed apps** and search
for `Windows Software Development Kit`. If you see one that starts with 10.0.26100 and
has another last number, uninstall it first. Then install 8249.

### Step 6: Install Python, CMake and Ninja

1. Download [Python 3.12.10](https://www.python.org/ftp/python/3.12.10/python-3.12.10-amd64.exe) and run it.
2. **Tick "Add python.exe to PATH"** at the bottom of the first window. Then click **Install Now**.
3. Close the black window from step 2 and open a new one (**Windows key**, type `cmd`, **Enter**).
4. Paste this line and press **Enter**. It installs CMake and Ninja:

```
python -m pip install cmake==4.5.2 ninja==1.13.2
```

### Step 7: Check your folders

Your folders must look like this. Big or small letters don't matter.

```
C:\samp
|-- build.bat
|-- cmake
|-- src
|-- third_party
|-- tools
`-- toolchains
    |-- vs2003
    |   |-- bin        cl.exe, link.exe, msvcr71.dll, msvcp71.dll and more
    |   |-- include    stdio.h, vector and more
    |   `-- lib        libcmt.lib, libcpmt.lib, oldnames.lib and more
    `-- dxsdk-apr2005
        |-- include    d3dx9.h, multimon.h and more
        `-- Lib
            `-- x86    d3dx9.lib, dxguid.lib
```

A common mistake is a folder inside a folder with the same name, like
`vs2003\bin\bin`. If you have that, move the files up one folder.

### Step 8: Build

Don't double-click `build.bat`, because its window closes before you can read the
result. Do this:

1. Open a new black window (**Windows key**, type `cmd`, **Enter**).
2. Paste these two lines and press **Enter**:

```
cd /d C:\samp
build.bat
```

3. Wait. It builds about 200 files. Yellow or strange `warning` lines are normal.

Near the start, you want to see this line. It means that you have all the right files:

```
All 239 compiler and SDK files are the tested ones.
```

At the end, you want to see this:

```
SHA-256  b72b5dbe725f81864ca3f78bc7063bda56cc05fc7188af822fa7a754432553a2
expected b72b5dbe725f81864ca3f78bc7063bda56cc05fc7188af822fa7a754432553a2
OK: dist\samp.dll is byte for byte the official samp.dll 0.3.7-R5.
```

**OK means you did it.** Your file is `C:\samp\dist\samp.dll`, and it is exactly the
same as the official one.

### If it doesn't say OK

| What you see | What to do |
|---|---|
| `Visual C++ .NET 2003 was not found` | Do step 3 again and compare with the folders in step 7 |
| `The DirectX SDK April 2005 was not found` | Do step 4 again and compare with the folders in step 7 |
| `Windows SDK 10.0.26100.0 was not found` | Do step 5 again |
| `CMake was not found` or `Ninja was not found` | Do step 6 again, then open a new black window |
| `Python 3 was not found` | Install Python again and tick "Add python.exe to PATH" |
| A message that `MSVCR71.dll` or `MSVCP71.dll` is missing | Do step 3, number 6 again |
| `These files are missing` | It lists the files. Put them in the folders it shows |
| `WARNING: these files are not the tested ones` | It lists the files. If `multimon.h` is there, do step 4, numbers 5 to 7 again. If many names have `Windows Kits` in them, you have the wrong Windows SDK, so do step 5 again |
| `MISMATCH` | Read the end of the text, under `Why:`. It names the wrong files. The same text is in `C:\samp\dist\mismatch.txt` |

After you fix something, **delete the folder `C:\samp\build`** and do step 8 again. The
old folder keeps the old settings.

If it names no file and still says MISMATCH, open an issue and paste the text from
`mismatch.txt`.

### Use the DLL

Copy `C:\samp\dist\samp.dll` into a GTA San Andreas installation with SA-MP 0.3.7-R5.
Keep a copy of the old `samp.dll` first. Neither the game nor SA-MP is part of this
repository.

## For coders

### What's inside

| Folder | Contents |
|---|---|
| `src/client` | samp.dll: the client source |
| `src/raknet`, `src/protocol` | the network layer |
| `third_party` | libraries built from source (LZMA, ttmath, DXUT) and the BASS and Detours libraries samp.dll links; curl and zlib are only used by the 0.3.DL version |
| `tools/parity/check.py` | checks the compiler and SDK files, and explains a samp.dll that isn't identical |
| `tools/parity/stamp.py` | writes the link-time header fields (time stamp, PDB GUID, Rich header, checksum) |
| `build.bat` | builds samp.dll and checks its SHA-256 |

The code is C++. The inline assembly that is left is short glue code: the hooks
placed in GTA San Andreas, the calls into its own functions and a few small
helpers.

### Requirements

The compiler and SDKs are not included. They go in a `toolchains` folder next to
`build.bat`:

| Folder | What goes there |
|---|---|
| `toolchains\vs2003` | Visual C++ .NET 2003 (13.10.3077): the `Vc7` folder's `bin`, `include` and `lib`. `bin` needs `cl.exe`, `c1.dll`, `c1xx.dll`, `c2.dll`, `link.exe`, `lib.exe`, `cvtres.exe`, `mspdb71.dll`, `msobj71.dll`, `msvcr71.dll` and `msvcp71.dll` |
| `toolchains\dxsdk-apr2005` | DirectX SDK (April 2005), the version samp.dll uses (`d3dx9_25.dll`): its `Include` and `Lib\x86` folders |
| `toolchains\winsdk` | Windows SDK **10.0.26100.8249**: its `Include\10.0.26100.0`, `Lib\10.0.26100.0\um\x86` and `bin\10.0.26100.0\x86` folders. Not needed if this version is installed on the PC |

You also need CMake 3.25 or newer, Ninja and Python 3. Visual Studio 2022 with
"C++ CMake tools for Windows" has CMake and Ninja, and `build.bat` finds them.

The original installers are also on the Internet Archive:
[Visual C++ Toolkit 2003](https://archive.org/details/microsoft-visual-c-toolkit-2003)
and [DirectX SDK April 2005](https://archive.org/details/dxsdk_apr2005). These two
downloads were not tried for this guide.

### Versions

- **Windows SDK:** use 10.0.26100.8249. Its headers are compiled into samp.dll, so
  another version can give a different file. Every 10.0.26100 release installs as
  `10.0.26100.0`, so `build.bat` can't tell them apart by the folder name, but it
  compares the files. Of 11 releases compared, only 8249 had all the tested files.
  Another one can give MISMATCH: with 10.0.26100.9457, the 0.3.DL
  version comes out different.
  If no 10.0.26100 SDK is found, `build.bat` prints a warning and uses the newest
  SDK installed.
- **Windows SDK without installing it:** the NuGet packages
  [Microsoft.Windows.SDK.CPP](https://www.nuget.org/packages/Microsoft.Windows.SDK.CPP/10.0.26100.8249) and
  [Microsoft.Windows.SDK.CPP.x86](https://www.nuget.org/packages/Microsoft.Windows.SDK.CPP.x86/10.0.26100.8249),
  version 10.0.26100.8249, have the same files. A `.nupkg` is a ZIP. From the first,
  copy `c\Include\10.0.26100.0` and `c\bin\10.0.26100.0\x86` to the same places in
  `toolchains\winsdk`. From the second, copy `c\um\x86` to
  `toolchains\winsdk\Lib\10.0.26100.0\um\x86`.
- **Compiler:** 13.10.3077 gives the identical file. The compiler, linker and
  runtime libraries of the free Visual C++ Toolkit 2003 (13.10.3052) do too, tested
  with `cvtres.exe` from 13.10.3077, which the Toolkit doesn't have. Newer compilers
  build a DLL with different bytes.
- **`kernel32.lib`:** not needed. The build makes its own, as every copy of it gives
  slightly different bytes.

`build.bat` compares every compiler and SDK file with the tested ones before it
starts. It stops if one is missing and lists the ones that are different. It doesn't
check `msvcr71.dll` and `msvcp71.dll`.

### What was tested

- `build.bat`, not changed, gave the identical file on Linux under Wine, from a fresh
  clone, with the compiler, library and DirectX files from the links in steps 3 and 4
  and the Windows SDK from NuGet. Wine used its own `msvcr71.dll` and `msvcp71.dll`.
- The identical file has also been built on macOS, with these same Windows tools
  running under Wine.
- `build.bat` on real Windows is **not confirmed yet**. If you try it, please open an
  issue and say what you got.

### Build under Wine

- Wine 9.0's own `cmd` breaks the build. It worked with the `cmd.exe` of Wine 10.0.
- Wine has no working `where` and no PowerShell, which `build.bat` uses. So run its
  steps by hand, with the Windows versions of CMake, Ninja and Python on Wine's PATH
  (`WINEPATH`), from the folder with `build.bat`:

```
wine cmake -S . -B build/vc71-cmake -G Ninja --toolchain cmake/vc71-toolchain.cmake -DCMAKE_BUILD_TYPE=Release -DSAMP_PARITY_FILL=ON
wine python -I tools/parity/check.py tools build/vc71-cmake
wine cmake --build build/vc71-cmake --target samp_client_dll
sha256sum build/vc71-cmake/src/client/samp.dll
```

## Disclaimer

An independent project, not affiliated with the SA-MP team, Rockstar Games or
Take-Two Interactive. You need your own legal copies of GTA San Andreas and
SA-MP. The compiler and the SDKs belong to Microsoft and are not part of this
repository. The download links go to other people's pages.

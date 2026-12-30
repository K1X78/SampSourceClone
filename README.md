# samp_clone: SA-MP 0.3.7-R5

A byte-for-byte rebuild of **samp.dll**, the SA-MP 0.3.7-R5 client, from C++ source code.

Built with the same compiler the original was built with, the output is identical
to the official `samp.dll`, every byte of all 1,204,224, including the PE header
and its checksum:

```
SHA-256  b72b5dbe725f81864ca3f78bc7063bda56cc05fc7188af822fa7a754432553a2
```

## What's inside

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

## Requirements

The compiler and SDKs are not included. Get your own copies and put them in a
`toolchains` folder next to `build.bat`:

| Folder | What goes there |
|---|---|
| `toolchains\vs2003` | Visual C++ .NET 2003 (13.10.3077): the `Vc7` folder's `bin`, `include` and `lib`. `bin` needs `cl.exe`, `c1.dll`, `c1xx.dll`, `c2.dll`, `link.exe`, `lib.exe`, `cvtres.exe`, `mspdb71.dll`, `msobj71.dll`, `msvcr71.dll` and `msvcp71.dll` |
| `toolchains\dxsdk-apr2005` | DirectX SDK (April 2005), the version samp.dll uses (`d3dx9_25.dll`): its `Include` and `Lib\x86` folders |
| `toolchains\winsdk` | Windows SDK **10.0.26100.8249**: its `Include\10.0.26100.0`, `Lib\10.0.26100.0\um\x86` and `bin\10.0.26100.0\x86` folders. Not needed if this version is installed on the PC |

You also need CMake 3.25 or newer, Ninja and Python 3. Visual Studio 2022 with
"C++ CMake tools for Windows" has CMake and Ninja, and `build.bat` finds them.

### Versions

- **Windows SDK:** use 10.0.26100.8249. Its headers are compiled into samp.dll, so
  another version can give a different file. If it's missing, `build.bat` prints a
  warning and uses the newest SDK installed.
- **Compiler:** 13.10.3077 gives the identical file. The compiler, linker and
  runtime libraries of the free Visual C++ Toolkit 2003 (13.10.3052) do too, tested
  with `cvtres.exe` from 13.10.3077, which the Toolkit doesn't have. Newer compilers
  build a DLL with different bytes.
- **`kernel32.lib`:** not needed. The build makes its own, as every copy of it gives
  slightly different bytes.

`build.bat` compares every compiler and SDK file with the tested ones before it
starts. It stops if one is missing and lists the ones that are different.

## Build

```
build.bat
```

It writes `dist\samp.dll` and prints its SHA-256 next to the expected one; the
last line says `OK` when the file is byte for byte the official samp.dll.

The identical file has been built on macOS, with these same Windows tools running
under Wine. `build.bat` on Windows with SDK 10.0.26100.8249 is not confirmed yet.

### If it says MISMATCH

`build.bat` then prints what is different and why, and saves it in
`dist\mismatch.txt`: the parts of samp.dll that differ, the functions they belong
to, and the compiler or SDK files that aren't the tested ones.

Fix the files it names, delete the `build` folder and run `build.bat` again. The
old folder keeps the old settings. If it names no file, open an issue with the
report.

### Using the DLL

Copy it into a GTA San Andreas installation with SA-MP 0.3.7-R5.
Neither the game nor SA-MP is part of this repository.

## Disclaimer

An independent project, not affiliated with the SA-MP team, Rockstar Games or
Take-Two Interactive. You need your own legal copies of GTA San Andreas and
SA-MP.

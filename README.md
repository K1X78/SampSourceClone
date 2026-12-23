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
| `tools/parity/stamp.py` | writes the link-time header fields (time stamp, PDB GUID, Rich header, checksum) |
| `build.bat` | builds samp.dll and checks its SHA-256 |

The code is C++. The inline assembly that is left is short glue code: the hooks
placed in GTA San Andreas, the calls into its own functions and a few small
helpers.

## Requirements

The compiler and SDKs are not included. Supply your own and put them under
`toolchains\` with this layout:

| Folder | What goes there |
|---|---|
| `toolchains\vs2003` | Visual C++ .NET 2003 (13.10.3077): the `Vc7` folder's `bin`, `include` and `lib`. `bin` needs `cl.exe`, `c1.dll`, `c1xx.dll`, `c2.dll`, `link.exe`, `lib.exe`, `cvtres.exe`, `rc.exe`, `rcdll.dll`, `mspdb71.dll`, `msobj71.dll`, `msvcr71.dll` and `msvcp71.dll` |
| `toolchains\dxsdk-apr2005` | DirectX SDK (April 2005), the version samp.dll uses (`d3dx9_25.dll`): its `Include` and `Lib\x86` folders |
| `toolchains\winsdk` | Windows SDK 10.0.26100.0: `Include\10.0.26100.0` and `Lib\10.0.26100.0\um\x86` (if it's missing, the newest installed Windows SDK is used) |

Also needed: CMake 3.25 or newer, Ninja and Python 3. Visual Studio 2022 with
"C++ CMake tools for Windows" provides CMake and Ninja, and `build.bat` finds them.

Only Visual C++ .NET 2003 build 13.10.3077 gives the identical file. The
Visual C++ Toolkit 2003 (13.10.3052) and newer compilers build a working DLL
that differs in its bytes.

## Build

```
build.bat
```

It writes `dist\samp.dll` and prints its SHA-256 next to the expected one; the
last line says `OK` when the file is byte for byte the official samp.dll.

To use the DLL, copy it into a GTA San Andreas installation with SA-MP 0.3.7-R5.
Neither the game nor SA-MP is part of this repository.

## Disclaimer

An independent project, not affiliated with the SA-MP team, Rockstar Games or
Take-Two Interactive. You need your own legal copies of GTA San Andreas and
SA-MP.

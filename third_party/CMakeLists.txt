# The vendored third-party sources.
#
# Historical embedded dependencies are pinned below. The separately identified
# LZMA SDK codec is a wire-compatible implementation dependency, with its own
# upstream version and hashes; it is not claimed as the embedded SDK version:
#
#   (The 0.3.7-R5 samp.dll holds neither zlib nor curl; the 0.3.DL one does.)
#   zlib   1.2.11   samp.dll: "1.2.11" and the zlib/crc32/adler32 symbol
#                   strings; CRC32 and other recovered compression paths.
#   curl   7.57.0   samp.dll: "libcurl/7.57.0" and the CURLOPT strings; the
#                   client downloads custom models over HTTP.

# The transferred client uses the full libcurl API, not the clone's WinHTTP
# adapter. Build its existing 7.57.0 sources with the original Schannel config.
if(WIN32 AND MSVC AND NOT SAMP_VC71)
    add_subdirectory(ports/curl "${CMAKE_CURRENT_BINARY_DIR}/curl")
endif()

# ------------------------------------------------------------------- zlib 1.2.11
set(SAMP_ZLIB_SOURCES
    zlib-1.2.11/adler32.c
    zlib-1.2.11/compress.c
    zlib-1.2.11/crc32.c
    zlib-1.2.11/deflate.c
    zlib-1.2.11/gzclose.c
    zlib-1.2.11/gzlib.c
    zlib-1.2.11/gzread.c
    zlib-1.2.11/gzwrite.c
    zlib-1.2.11/infback.c
    zlib-1.2.11/inffast.c
    zlib-1.2.11/inflate.c
    zlib-1.2.11/inftrees.c
    zlib-1.2.11/trees.c
    zlib-1.2.11/uncompr.c
    zlib-1.2.11/zutil.c
)
if(SAMP_VC71)
    # samp.dll's zlib is the inflate side only: it holds none of the deflate,
    # gz* or compress/uncompress code.
    list(REMOVE_ITEM SAMP_ZLIB_SOURCES
        zlib-1.2.11/compress.c zlib-1.2.11/deflate.c zlib-1.2.11/gzclose.c
        zlib-1.2.11/gzlib.c zlib-1.2.11/gzread.c zlib-1.2.11/gzwrite.c
        zlib-1.2.11/infback.c zlib-1.2.11/trees.c zlib-1.2.11/uncompr.c)
endif()
add_library(samp_zlib ${SAMP_DLL_LIBRARY_TYPE} ${SAMP_ZLIB_SOURCES})
target_include_directories(samp_zlib
    PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/zlib-1.2.11>
)
if(SAMP_VC71)
    # samp.dll's zlib was built with zlib's own win32/Makefile.msc flags, -O2 -Oy-.
    target_compile_options(samp_zlib PRIVATE /w /Ob2 /Oy-)
    target_compile_definitions(samp_zlib PRIVATE _CRT_SECURE_NO_WARNINGS)
elseif(MSVC)
    target_compile_options(samp_zlib PRIVATE /w)
    target_compile_definitions(samp_zlib PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()
set_target_properties(samp_zlib PROPERTIES POSITION_INDEPENDENT_CODE ON)
add_library(samp::zlib ALIAS samp_zlib)

# LZMA SDK codec for the verified raw model-block format (lc3/lp0/pb2/dict64K).
# Public-domain ANSI C subset of SDK 16.04, the version samp.dll links; see
# lzma-sdk-16.04/UPSTREAM.json. The sources are in samp.dll's object order.
add_library(samp_lzma ${SAMP_DLL_LIBRARY_TYPE}
    lzma-sdk-16.04/Alloc.c lzma-sdk-16.04/LzFind.c lzma-sdk-16.04/LzmaDec.c
    lzma-sdk-16.04/LzmaEnc.c lzma-sdk-16.04/LzmaLib.c)
target_include_directories(samp_lzma PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/lzma-sdk-16.04)
target_compile_definitions(samp_lzma PRIVATE _7ZIP_ST WINDOWS_IGNORE_PACKING_MISMATCH)
if(MSVC)
    # samp.dll's client sources include the SDK headers with /Zp1; the SDK is
    # built the same way, as samp.dll's own copy was (packed CRangeEnc)
    target_compile_options(samp_lzma PRIVATE /w /Zp1 $<$<BOOL:${SAMP_VC71}>:/Ob1>)
endif()
set_target_properties(samp_lzma PROPERTIES POSITION_INDEPENDENT_CODE ON)
add_library(samp::lzma ALIAS samp_lzma)


# RakNet lives in src/raknet.

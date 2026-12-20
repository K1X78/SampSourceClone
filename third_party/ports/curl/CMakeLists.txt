set(_curl_root "${PROJECT_SOURCE_DIR}/third_party/curl-7.57.0")
# Use upstream's explicit source manifest (including authentication and TLS),
# rather than a glob that silently changes the library as files are added.
file(READ "${_curl_root}/lib/Makefile.inc" _curl_manifest)
string(REPLACE "\\\n" " " _curl_manifest "${_curl_manifest}")
string(REPLACE "\\\r\n" " " _curl_manifest "${_curl_manifest}")
set(_curl_sources)
foreach(_list LIB_CFILES LIB_VAUTH_CFILES LIB_VTLS_CFILES)
    string(REGEX MATCH "\n${_list} = ([^\r\n]+)" _match "${_curl_manifest}")
    if(NOT _match)
        message(FATAL_ERROR "Missing curl source manifest section ${_list}")
    endif()
    separate_arguments(_entries UNIX_COMMAND "${CMAKE_MATCH_1}")
    foreach(_entry IN LISTS _entries)
        list(APPEND _curl_sources "${_curl_root}/lib/${_entry}")
    endforeach()
endforeach()
if(SAMP_VC71)
    # samp.dll's curl holds no SASL, Kerberos, NTLM core, fnmatch, HMAC,
    # SHA-256, DES or gethostname code.
    foreach(_unused curl_sasl.c vauth/krb5_sspi.c curl_ntlm_core.c curl_fnmatch.c
            vauth/cram.c vauth/cleartext.c vauth/oauth2.c hmac.c sha256.c curl_des.c
            curl_endian.c curl_gethostname.c)
        list(REMOVE_ITEM _curl_sources "${_curl_root}/lib/${_unused}")
    endforeach()
endif()
# A static library, also for samp.dll: it links only the curl and zlib objects
# it references, in the order the linker pulls them from one library.
add_library(samp_curl STATIC ${_curl_sources})
add_library(samp::curl ALIAS samp_curl)
target_include_directories(samp_curl
    PUBLIC "${_curl_root}/include"
    PRIVATE "${_curl_root}/lib")
if(SAMP_VC71)
    # Every source but two starts with curl_setup.h: it is parsed once.
    set(_curl_pch_sources ${_curl_sources})
    # curl_addrinfo.c is compiled without it: from a precompiled header the
    # wspiapi.h inline functions are emitted after their caller, not first
    list(REMOVE_ITEM _curl_pch_sources "${_curl_root}/lib/strtoofft.c" "${_curl_root}/lib/timeval.c"
        "${_curl_root}/lib/curl_addrinfo.c")
    samp_vc71_precompile(samp_curl curl_setup.h ${_curl_pch_sources})
endif()
target_compile_definitions(samp_curl PRIVATE
    BUILDING_LIBCURL CURL_STATICLIB USE_WINDOWS_SSPI USE_SCHANNEL
    HAVE_LIBZ HAVE_ZLIB_H _CRT_SECURE_NO_WARNINGS _CRT_NONSTDC_NO_DEPRECATE
    WINDOWS_IGNORE_PACKING_MISMATCH
    # samp.dll's curl was built for the Windows NT 4 target of its SDK: getaddrinfo
    # through wspiapi.h, GetVersionEx, GetTickCount and curl's own poll flags
    _WIN32_WINNT=0x0400 SAMP_CURL_LEGACY_TARGET
    # and with HTTP(S) only: its only protocol handlers are http and https, and it
    # imports nothing from wldap32.dll
    HTTP_ONLY)
# samp.dll's curl uses the default 8-byte packing (its internal struct offsets
# match it, not /Zp4). Its <tchar.h> calls are the single-byte ones (strchr,
# not _mbschr): it was built without _MBCS.
if(SAMP_VC71)
    target_compile_options(samp_curl PRIVATE /w /Ob2 /U_MBCS)
    # zlib is an object library: its objects are archived after curl's.
    target_link_libraries(samp_curl PRIVATE samp::zlib)
else()
    target_compile_options(samp_curl PRIVATE /w /MP4)
    target_link_libraries(samp_curl PRIVATE samp::zlib ws2_32 crypt32 secur32)
endif()

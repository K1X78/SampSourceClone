# Helpers for the Visual C++ 2003 build of samp.dll (vc71-toolchain.cmake).

# Writes <path> only when its content changes, so builds stay incremental.
function(samp_vc71_write path content)
    file(WRITE "${path}.tmp" "${content}")
    file(COPY_FILE "${path}.tmp" "${path}" ONLY_IF_DIFFERENT)
    file(REMOVE "${path}.tmp")
endfunction()

# samp_vc71_import_library(<target> <def>)
#
# The import library of a DLL from a .def file whose names carry their
# __stdcall decoration (Name@8), optionally "@ordinal NONAME". The 2003 linker
# cannot read the current SDK's import libraries, and link /lib /def would keep
# the decoration in the import name; so a stub DLL exporting the undecorated
# names is linked, and its import library imports them by name (or ordinal).
function(samp_vc71_import_library target def)
    file(STRINGS "${def}" _lines)
    set(_dll "")
    set(_code "/* Generated from ${def}. */\n")
    set(_exports "")
    foreach(_line IN LISTS _lines)
        if(_line MATCHES "^LIBRARY[ \t]+([^ \t]+)")
            set(_dll "${CMAKE_MATCH_1}")
        elseif(_line MATCHES "^[ \t]+([A-Za-z_][A-Za-z0-9_]*)(@([0-9]+))?([ \t]+@([0-9]+)[ \t]+NONAME)?")
            set(_name "${CMAKE_MATCH_1}")
            set(_bytes "${CMAKE_MATCH_3}")
            set(_ordinal "${CMAKE_MATCH_5}")
            if(_bytes STREQUAL "")
                string(APPEND _code "void ${_name}(void) {}\n")
            else()
                math(EXPR _count "${_bytes} / 4")
                set(_params "void")
                if(_count GREATER 0)
                    set(_params "int a0")
                endif()
                if(_count GREATER 1)
                    math(EXPR _last "${_count} - 1")
                    foreach(_i RANGE 1 ${_last})
                        string(APPEND _params ", int a${_i}")
                    endforeach()
                endif()
                string(APPEND _code "void __stdcall ${_name}(${_params}) {}\n")
            endif()
            if(_ordinal STREQUAL "")
                string(APPEND _exports "    ${_name}\n")
            else()
                string(APPEND _exports "    ${_name} @${_ordinal} NONAME\n")
            endif()
        endif()
    endforeach()
    if(NOT _dll)
        message(FATAL_ERROR "${def}: no LIBRARY statement")
    endif()
    get_filename_component(_base "${_dll}" NAME_WE)
    set(_dir "${CMAKE_CURRENT_BINARY_DIR}/vc71_implib/${_base}")
    file(MAKE_DIRECTORY "${_dir}")
    samp_vc71_write("${_dir}/${_base}_stub.c" "${_code}")
    samp_vc71_write("${_dir}/${_base}.def" "LIBRARY ${_dll}\nEXPORTS\n${_exports}")
    add_library(${target} SHARED "${_dir}/${_base}_stub.c" "${_dir}/${_base}.def")
    set_target_properties(${target} PROPERTIES OUTPUT_NAME "${_base}"
        ARCHIVE_OUTPUT_DIRECTORY "${_dir}" RUNTIME_OUTPUT_DIRECTORY "${_dir}")
    target_compile_options(${target} PRIVATE /Zl)
    target_link_options(${target} PRIVATE /NOENTRY /NODEFAULTLIB)
endfunction()

# samp_vc71_precompile(<target> <header> [FORCED] <sources...>)
#
# Precompiles <header> once for <sources>, which start with it (or the target
# force-includes it: FORCED). The 2003 preprocessor needs minutes for the
# current SDK headers; a precompiled header only saves parsing, the code is
# the same.
function(samp_vc71_precompile target header)
    cmake_parse_arguments(PARSE_ARGV 2 _arg "FORCED" "" "")
    set(_sources ${_arg_UNPARSED_ARGUMENTS})
    list(GET _sources 0 _first)
    get_filename_component(_ext "${_first}" LAST_EXT)
    set(_pch "${CMAKE_CURRENT_BINARY_DIR}/${target}.pch")
    set(_stub "${CMAKE_CURRENT_BINARY_DIR}/${target}_pch${_ext}")
    if(_arg_FORCED)
        samp_vc71_write("${_stub}" "/* precompiled ${header} */\n")
    else()
        samp_vc71_write("${_stub}" "#include \"${header}\"\n")
    endif()
    target_sources(${target} PRIVATE "${_stub}")
    set_source_files_properties("${_stub}" PROPERTIES
        COMPILE_OPTIONS "/Yc${header};/Fp${_pch}" OBJECT_OUTPUTS "${_pch}")
    foreach(_src IN LISTS _sources)
        set_property(SOURCE "${_src}" APPEND PROPERTY COMPILE_OPTIONS "/Yu${header}" "/Fp${_pch}")
        set_property(SOURCE "${_src}" APPEND PROPERTY OBJECT_DEPENDS "${_pch}")
    endforeach()
endfunction()

# samp_vc71_resource_object(<target> <rc>)
#
# Compiles a resource script and converts it to an object with cvtres.exe: Visual
# C++ .NET 2003's, or the .NET Framework's when the compiler is the toolkit's,
# which has none.
function(samp_vc71_resource_object target rc)
    find_program(SAMP_CVTRES cvtres.exe
        PATHS "${SAMP_VC71_DIR}/bin"
              "$ENV{WINDIR}/Microsoft.NET/Framework/v4.0.30319"
              "$ENV{WINDIR}/Microsoft.NET/Framework/v2.0.50727"
        NO_DEFAULT_PATH)
    if(NOT SAMP_CVTRES)
        message(FATAL_ERROR "cvtres.exe not found (.NET Framework)")
    endif()
    get_filename_component(_name "${rc}" NAME_WE)
    set(_res "${CMAKE_CURRENT_BINARY_DIR}/${_name}.res")
    set(_obj "${CMAKE_CURRENT_BINARY_DIR}/${_name}_res.obj")
    set(_inc)
    foreach(_dir IN LISTS CMAKE_RC_STANDARD_INCLUDE_DIRECTORIES)
        list(APPEND _inc "/i" "${_dir}")
    endforeach()
    add_custom_command(OUTPUT "${_obj}"
        COMMAND "${CMAKE_RC_COMPILER}" /nologo ${_inc} /fo "${_res}" "${rc}"
        COMMAND "${SAMP_CVTRES}" /nologo /machine:x86 "/out:${_obj}" "${_res}"
        DEPENDS "${rc}"
        COMMENT "Compiling ${_name}.rc"
        VERBATIM)
    target_sources(${target} PRIVATE "${_obj}")
    set_source_files_properties("${_obj}" PROPERTIES EXTERNAL_OBJECT TRUE GENERATED TRUE)
endfunction()

# Every source force-includes the C++11 spellings the 2003 compiler lacks.
add_compile_options("/FI${CMAKE_CURRENT_LIST_DIR}/../third_party/ports/vc71/include/vc71_compat.h")

# The current SDK's wincrypt.h gives one enum a C++11 underlying type; a copy
# without it is searched first.
set(SAMP_VC71_INCLUDE "${CMAKE_BINARY_DIR}/vc71_include")
file(READ "${SAMP_WINSDK_INCLUDE}/um/wincrypt.h" _samp_wincrypt)
string(REGEX REPLACE "#define WINCRYPT_DWORD_CPP_ONLY[ \t]*:[ \t]*DWORD" "#define WINCRYPT_DWORD_CPP_ONLY"
    _samp_wincrypt "${_samp_wincrypt}")
file(MAKE_DIRECTORY "${SAMP_VC71_INCLUDE}")
samp_vc71_write("${SAMP_VC71_INCLUDE}/wincrypt.h" "${_samp_wincrypt}")
# ws2tcpip.h includes wspiapi.h (getaddrinfo loaded at run time) for targets
# before Windows XP; the current SDK also requires NTDDI_WIN2K, which it does not
# allow with the NT 4 target curl is built for, so the copy drops that check.
file(READ "${SAMP_WINSDK_INCLUDE}/um/wspiapi.h" _samp_wspiapi)
string(REPLACE "#if (NTDDI_VERSION >= NTDDI_WIN2K)" "#if 1" _samp_wspiapi "${_samp_wspiapi}")
# and the analysis statement among WspiapiLoad's declarations, which C89 rejects
string(REGEX REPLACE "__analysis_assume\\([^;]*\\);" "" _samp_wspiapi "${_samp_wspiapi}")
# The 2003 SDK returned the result of getaddrinfo and getnameinfo as it was;
# the later SDK also passes it to WSASetLastError.
string(REGEX REPLACE "iError = (\\(\\*pfGet[A-Za-z]+\\)\\([^;]*\\));[ \t\r\n]*WSASetLastError\\(iError\\);[ \t\r\n]*return iError;"
    "return \\1;" _samp_wspiapi "${_samp_wspiapi}")
# The 2003 SDK declared WspiapiLegacyGetNameInfo's socket length as size_t (an
# unsigned compare); the later SDK uses socklen_t.
string(REPLACE "socklen_t       tSocketLength," "size_t          tSocketLength," _samp_wspiapi "${_samp_wspiapi}")
samp_vc71_write("${SAMP_VC71_INCLUDE}/wspiapi.h" "${_samp_wspiapi}")
include_directories(BEFORE "${SAMP_VC71_INCLUDE}")

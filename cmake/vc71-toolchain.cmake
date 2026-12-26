# samp.dll's compiler: Visual C++ .NET 2003 (cl and link 13.10.3077), the
# compiler the official samp.dll 0.3.7-R5 was built with.
#
#   cmake -S . -B build/vc71-cmake -G Ninja --toolchain cmake/vc71-toolchain.cmake
#   cmake --build build/vc71-cmake
#
# SAMP_VC71_DIR is Visual Studio .NET 2003's Vc7 folder (bin, include, lib),
# with mspdb71.dll copied next to link.exe: the compiler, the linker and the
# static runtime (libcmt, libcpmt) of the official build. The Visual C++
# Toolkit 2003 has the same layout but an older build (13.10.3052) and runtime.
# The Windows headers come from the installed Windows SDK and the import
# libraries are generated from third_party/ports/vc71/lib.

set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR x86)

# The toolchains come with the repository (toolchains/); a sibling
# ../toolchains folder is the older layout.
if(EXISTS "${CMAKE_CURRENT_LIST_DIR}/../toolchains/vs2003/bin/cl.exe")
    set(_samp_toolchains "${CMAKE_CURRENT_LIST_DIR}/../toolchains")
else()
    set(_samp_toolchains "${CMAKE_CURRENT_LIST_DIR}/../../toolchains")
endif()
set(SAMP_VC71_DIR "${_samp_toolchains}/vs2003" CACHE PATH
    "Visual C++ .NET 2003 (bin/cl.exe, include, lib)")
get_filename_component(SAMP_VC71_DIR "${SAMP_VC71_DIR}" ABSOLUTE)
if(NOT EXISTS "${SAMP_VC71_DIR}/bin/cl.exe")
    message(FATAL_ERROR "Set SAMP_VC71_DIR to Visual C++ .NET 2003's Vc7 folder.")
endif()

# The Windows SDK 10.0.26100.0 headers, from toolchains/winsdk or installed, for
# windows.h and the other headers. Another version can change samp.dll's bytes;
# without this one the newest installed Windows 10/11 SDK is used.
if(NOT SAMP_WINSDK_INCLUDE AND EXISTS "${_samp_toolchains}/winsdk/Include/10.0.26100.0/um/windows.h")
    get_filename_component(_samp_sdk "${_samp_toolchains}/winsdk/Include/10.0.26100.0" ABSOLUTE)
    set(SAMP_WINSDK_INCLUDE "${_samp_sdk}" CACHE PATH "Windows SDK Include/<version> directory")
endif()
set(_samp_sdk "C:/Program Files (x86)/Windows Kits/10/Include/10.0.26100.0")
if(NOT SAMP_WINSDK_INCLUDE AND EXISTS "${_samp_sdk}/um/windows.h")
    set(SAMP_WINSDK_INCLUDE "${_samp_sdk}" CACHE PATH "Windows SDK Include/<version> directory")
endif()
if(NOT SAMP_WINSDK_INCLUDE)
    file(GLOB _samp_sdks "C:/Program Files (x86)/Windows Kits/10/Include/10.*")
    list(SORT _samp_sdks COMPARE NATURAL ORDER DESCENDING)
    list(GET _samp_sdks 0 _samp_sdk)
    set(SAMP_WINSDK_INCLUDE "${_samp_sdk}" CACHE PATH "Windows SDK Include/<version> directory")
endif()
string(REPLACE "/Include/" "/bin/" _samp_sdk_bin "${SAMP_WINSDK_INCLUDE}")

set(CMAKE_C_COMPILER "${SAMP_VC71_DIR}/bin/cl.exe")
set(CMAKE_CXX_COMPILER "${SAMP_VC71_DIR}/bin/cl.exe")
set(CMAKE_LINKER "${SAMP_VC71_DIR}/bin/link.exe")
set(CMAKE_AR "${SAMP_VC71_DIR}/bin/link.exe")
set(CMAKE_RC_COMPILER "${_samp_sdk_bin}/x86/rc.exe")
set(CMAKE_MT "")
# link /lib builds the static libraries (the toolkit has no lib.exe).
set(CMAKE_USER_MAKE_RULES_OVERRIDE "${CMAKE_CURRENT_LIST_DIR}/vc71-rules.cmake")

set(_samp_vc71_include
    "${CMAKE_CURRENT_LIST_DIR}/../third_party/ports/vc71/include"
    "${SAMP_VC71_DIR}/include"
    "${SAMP_WINSDK_INCLUDE}/um"
    "${SAMP_WINSDK_INCLUDE}/shared")
set(CMAKE_C_STANDARD_INCLUDE_DIRECTORIES ${_samp_vc71_include})
set(CMAKE_CXX_STANDARD_INCLUDE_DIRECTORIES ${_samp_vc71_include})
set(CMAKE_RC_STANDARD_INCLUDE_DIRECTORIES "${SAMP_WINSDK_INCLUDE}/um" "${SAMP_WINSDK_INCLUDE}/shared")
foreach(_samp_kind EXE SHARED MODULE)
    set(CMAKE_${_samp_kind}_LINKER_FLAGS_INIT "/LIBPATH:\"${SAMP_VC71_DIR}/lib\"")
endforeach()

# sa-mp.vcproj's Release code generation (/O2 /Oi /Ot /GF /Gy), no debug
# information: the 2003 compiler cannot share one PDB between parallel jobs.
set(CMAKE_BUILD_TYPE Release CACHE STRING "")
set(CMAKE_C_FLAGS_INIT "/D_MBCS")
set(CMAKE_CXX_FLAGS_INIT "/D_MBCS")
# No kernel32.lib: its import hints end up in samp.dll and every copy has its
# own, so it is generated like the other import libraries. CMake's compiler
# test then has nothing to link an .exe with and builds a static library.
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
set(CMAKE_C_STANDARD_LIBRARIES "" CACHE STRING "")
set(CMAKE_CXX_STANDARD_LIBRARIES "" CACHE STRING "")
set(CMAKE_C_FLAGS_RELEASE_INIT "/O2 /Oi /Ot /DNDEBUG")
set(CMAKE_CXX_FLAGS_RELEASE_INIT "/O2 /Oi /Ot /DNDEBUG")
set(CMAKE_MSVC_RUNTIME_LIBRARY MultiThreaded)
set(CMAKE_TRY_COMPILE_CONFIGURATION Release)

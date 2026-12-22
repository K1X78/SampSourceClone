# samp.dll, built from these sources with Visual C++ .NET 2003 -- the compiler
# and linker of the official samp.dll -- in one plain link
# (cmake/vc71-toolchain.cmake).
if(NOT SAMP_VC71)
    return()
endif()
if(NOT TARGET samp::raknet_client)
    message(FATAL_ERROR "samp.dll requires the complete RakNet 3.x dependency.")
endif()

# The client sources, in the order samp.dll links its objects: the network
# units, then (after RakNet) the interface units, then (after DXUtil and
# D3DUtil) DXUT and the game units, then (after LZMA) main, dllmain and gui.
set(SAMP_CLIENT_NET_SOURCES
    net/labelpool.cpp
    net/actorpool.cpp
    events.cpp
    net/gangzonepool.cpp
    httpclient.cpp
    net/localplayer.cpp
    net/menupool.cpp
    net/netgame.cpp
)
set(SAMP_CLIENT_POOL_SOURCES
    game/custommodels.cpp
    net/netrpc.cpp
    net/objectpool.cpp
    net/pickuppool.cpp
    net/playerpool.cpp
)
set(SAMP_CLIENT_SCRIPT_SOURCES
    net/remoteplayer.cpp
    runutil.cpp
    net/scriptrpc.cpp
    net/textdrawpool.cpp
    net/vehiclepool.cpp
)
set(SAMP_CLIENT_UI_SOURCES
    net/netauth.cpp
    exceptions.cpp
    filesystem.cpp
    netstats.cpp
    subclass.cpp
    filehooks.cpp
    md5.cpp
    filechecks.cpp
    archivesha1.cpp
    archive_hash.cpp
    ArchiveFS.cpp
    CryptoContext.cpp
    CryptoFns.cpp
    Hasher.cpp
    KeyPair.cpp
    Signer.cpp
    TinyEncrypt.cpp
    config.cpp
    audiostream.cpp
    chatbubble.cpp
    chatwindow.cpp
    cmdprocs.cpp
    cmdwindow.cpp
    deathwindow.cpp
    downloadwindow.cpp
    helpdialog.cpp
    label.cpp
    game/model_preview.cpp
    licenseplate.cpp
    objectselection.cpp
    playertags.cpp
    scoreboard.cpp
    dialog.cpp
    objectmaterialtext.cpp
    spawnscreen.cpp
    svrnetstats.cpp
    textdrawselection.cpp
    renderpanel.cpp
    objectedit.cpp
    d3dhook/ID3DXFontHook.cpp
    d3dhook/screenshot.cpp
    d3dhook/IDirect3DDevice9Hook.cpp
)
set(SAMP_CLIENT_GAME_SOURCES
    game/actor.cpp
    game/aimstuff.cpp
    game/animation.cpp
    game/building_removal.cpp
    game/camera.cpp
    anticheat.cpp
    game/debug.cpp
    game/debugscript.cpp
    game/entity.cpp
)
set(SAMP_CLIENT_HOOK_SOURCES
    game/font.cpp
    game/game.cpp
    game/audio.cpp
    game/hooks.cpp
)
set(SAMP_CLIENT_PED_SOURCES
    game/keystuff.cpp
    menu.cpp
    game/modeltable.cpp
    game/object.cpp
    game/patches.cpp
    game/playerped.cpp
    game/rwstuff.cpp
    game/scripting.cpp
)
set(SAMP_CLIENT_MODEL_SOURCES
    game/task.cpp
    game/textdrawtexture.cpp
    game/textdraw.cpp
    game/util.cpp
    game/vehicle.cpp
    game/skinhierarchy.cpp
    game/skinnedmesh.cpp
    game/modelcollision.cpp
    game/dfffile.cpp
    game/modelfile.cpp
    game/modelgeometry.cpp
    game/txdfile.cpp
)
set(SAMP_CLIENT_TAIL_SOURCES
    main.cpp
    dllmain.cpp
    fontrender.cpp
    gui.cpp
)
set(SAMP_CLIENT_SOURCES ${SAMP_CLIENT_NET_SOURCES} ${SAMP_CLIENT_POOL_SOURCES}
    ${SAMP_CLIENT_SCRIPT_SOURCES} ${SAMP_CLIENT_UI_SOURCES}
    ${SAMP_CLIENT_GAME_SOURCES} ${SAMP_CLIENT_HOOK_SOURCES} ${SAMP_CLIENT_PED_SOURCES}
    ${SAMP_CLIENT_MODEL_SOURCES} ${SAMP_CLIENT_TAIL_SOURCES})

set(_samp_root "${CMAKE_CURRENT_SOURCE_DIR}/../..")
get_filename_component(_samp_root "${_samp_root}" ABSOLUTE)

# The DXUT units: those SA-MP modified live in src/client/dxut. samp.dll
# does not link DXUTsound (it imports neither DSOUND nor the mmio functions).
set(SAMP_CLIENT_DXUT_SOURCES
    "${_samp_root}/third_party/dxut/dxstdafx.cpp"
    "${_samp_root}/third_party/dxut/DXUT.cpp"
    "${_samp_root}/third_party/dxut/DXUTenum.cpp"
    dxut/DXUTgui.cpp
    dxut/DXUTMesh.cpp
    dxut/DXUTmisc.cpp
    "${_samp_root}/third_party/dxut/DXUTmedia.cpp"
    "${_samp_root}/third_party/dxut/DXUTSettingsDlg.cpp"
    dxut/DXUTUniBuffer.cpp
)

# The D3DX headers of the installed DirectX SDK (June 2010); samp.dll imports
# D3DX from d3dx9_25.dll (April 2005), from the April 2005 SDK's import library.
# (the repository carries its Include folder in toolchains/dxsdk-jun2010)
if(EXISTS "${_samp_root}/toolchains/dxsdk-jun2010/Include/d3dx9.h")
    set(SAMP_DXSDK_DIR "${_samp_root}/toolchains/dxsdk-jun2010" CACHE PATH "DirectX SDK with the D3DX9 headers")
endif()
set(SAMP_DXSDK_DIR "$ENV{DXSDK_DIR}" CACHE PATH "DirectX SDK with the D3DX9 headers")
if(NOT SAMP_DXSDK_DIR AND EXISTS "C:/Program Files (x86)/Microsoft DirectX SDK (June 2010)/Include/d3dx9.h")
    set(SAMP_DXSDK_DIR "C:/Program Files (x86)/Microsoft DirectX SDK (June 2010)" CACHE PATH
        "DirectX SDK with the D3DX9 headers" FORCE)
endif()
file(TO_CMAKE_PATH "${SAMP_DXSDK_DIR}" _samp_dxsdk_dir)
string(REGEX REPLACE "/$" "" _samp_dxsdk_dir "${_samp_dxsdk_dir}")
if(NOT EXISTS "${_samp_dxsdk_dir}/Include/d3dx9.h")
    message(FATAL_ERROR "Set SAMP_DXSDK_DIR to the DirectX SDK (June 2010).")
endif()
# dxguid.lib of the DirectX 9.0c SDK (April 2005), which the
# 2003 linker reads.
if(EXISTS "${_samp_root}/toolchains/dxsdk-apr2005/Lib/x86/dxguid.lib")
    set(_samp_dxsdk_legacy "${_samp_root}/toolchains/dxsdk-apr2005")
else()
    set(_samp_dxsdk_legacy "${_samp_root}/../toolchains/dxsdk-apr2005")
endif()
set(SAMP_DXSDK_LEGACY_DIR "${_samp_dxsdk_legacy}" CACHE PATH
    "DirectX SDK (April 2005) with Lib/x86/dxguid.lib")
get_filename_component(SAMP_DXSDK_LEGACY_DIR "${SAMP_DXSDK_LEGACY_DIR}" ABSOLUTE)
if(NOT EXISTS "${SAMP_DXSDK_LEGACY_DIR}/Lib/x86/dxguid.lib")
    message(FATAL_ERROR "Set SAMP_DXSDK_LEGACY_DIR to the DirectX SDK (April 2005).")
endif()

# DXUtil and D3DUtil have ANSI and forced-header overrides in sa-mp.vcproj, so
# the D3D9 preinclude cannot mask their D3D7 types.
add_library(samp_dxutil OBJECT
    "${_samp_root}/third_party/dxut/D3DUtil.cpp"
    "${_samp_root}/third_party/dxut/DXUtil.cpp"
)
target_include_directories(samp_dxutil PRIVATE
    "${_samp_dxsdk_dir}/Include"
    "${_samp_root}/third_party/ports/dxsdk-compat")
target_compile_definitions(samp_dxutil PRIVATE
    WINDOWS_IGNORE_PACKING_MISMATCH _CRT_SECURE_NO_WARNINGS)
target_compile_options(samp_dxutil PRIVATE /FIwindows.h /Zp1 /GR- /Ob2 /w)

# The client units are split into object libraries only to place RakNet, DXUtil
# and LZMA between them on the link line; they share these settings.
add_library(samp_client_settings INTERFACE)

# This directory is the include root the sources were written against, so
# "main.h", "game/game.h" and "BitStream.h" resolve as they did there.
target_include_directories(samp_client_settings INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${_samp_dxsdk_dir}/Include"
    "${_samp_root}/src/raknet/Include"
    "${_samp_root}/src/raknet/Source"
    # DXUT owns the forced precompiled header (dxstdafx.h).
    "${CMAKE_CURRENT_SOURCE_DIR}/dxut"
    "${_samp_root}/third_party/dxut"
    "${_samp_root}/third_party/bass"
    "${_samp_root}/third_party/detours"
    # <dxerr9.h> of the old DirectX SDK.
    "${_samp_root}/third_party/ports/dxsdk-compat"
    # netgame.cpp includes "ttmath/ttmathuint.h".
    "${_samp_root}/third_party"
)

target_compile_definitions(samp_client_settings INTERFACE
    NDEBUG
    _USRDLL
    # sa-mp.vcproj builds with the multi-byte character set: the Win32, D3DX
    # and DXUT strings are char (DXUT converted from its WCHAR original).
    _MBCS
    STRSAFE_NO_DEPRECATE
    CURL_STATICLIB
    SAMP_DIRECT_GTA_GLOBALS
    # DXUT renders with the level 8 DirectSound interfaces.
    DIRECTSOUND_VERSION=0x0800
    # The current Windows SDK asserts on /Zp1 unless this is defined.
    WINDOWS_IGNORE_PACKING_MISMATCH
    _CRT_SECURE_NO_WARNINGS
    _ITERATOR_DEBUG_LEVEL=0
)

# sa-mp.vcproj's Release settings: /O2 /Ob2 /GF /Gy /EHsc /MT /Zp1 /GR-, with
# dxstdafx.h force-included.
target_compile_options(samp_client_settings INTERFACE /Ob2 /GF /Gy /GR- /Zp1 /FIdxstdafx.h /w)

# Layout scaffolding for the parity work: tools/parity/mkorder.py --fill
# generates 0xCC filler functions that keep every function at its official
# RVA while the clone's function sizes still differ. Off for real builds.
option(SAMP_PARITY_FILL "Link mkorder.py --fill layout fillers" OFF)
if(SAMP_PARITY_FILL)
    list(APPEND SAMP_CLIENT_SCRIPT_SOURCES parity/fill_head.cpp)
    list(APPEND SAMP_CLIENT_SCRIPT_SOURCES parity/fill_bss.cpp)
    list(APPEND SAMP_CLIENT_TAIL_SOURCES parity/fill_tail.cpp)
endif()
add_library(samp_client_net OBJECT ${SAMP_CLIENT_NET_SOURCES})
add_library(samp_client_pool OBJECT ${SAMP_CLIENT_POOL_SOURCES})
add_library(samp_client_script OBJECT ${SAMP_CLIENT_SCRIPT_SOURCES})
add_library(samp_client_ui OBJECT ${SAMP_CLIENT_UI_SOURCES})
add_library(samp_client_game OBJECT ${SAMP_CLIENT_DXUT_SOURCES} ${SAMP_CLIENT_GAME_SOURCES})
add_library(samp_client_hook OBJECT ${SAMP_CLIENT_HOOK_SOURCES})
add_library(samp_client_ped OBJECT ${SAMP_CLIENT_PED_SOURCES})
add_library(samp_client_model OBJECT ${SAMP_CLIENT_MODEL_SOURCES})
add_library(samp_client_tail OBJECT ${SAMP_CLIENT_TAIL_SOURCES})
# The precompiled header has a library of its own, which the other client
# units depend on; its object holds no code and links last.
add_library(samp_client_pch OBJECT)
add_library(samp_client_dll SHARED)
# The usage requirements the units had from linking RakNet, curl, zlib and LZMA.
foreach(_lib samp_raknet_client samp_curl samp_zlib samp_lzma)
    target_include_directories(samp_client_settings INTERFACE
        $<TARGET_PROPERTY:${_lib},INTERFACE_INCLUDE_DIRECTORIES>)
    target_compile_definitions(samp_client_settings INTERFACE
        $<TARGET_PROPERTY:${_lib},INTERFACE_COMPILE_DEFINITIONS>)
endforeach()
foreach(_target samp_client_net samp_client_pool samp_client_script samp_client_ui samp_client_game
        samp_client_hook samp_client_ped samp_client_model samp_client_tail samp_client_pch)
    target_link_libraries(${_target} PRIVATE samp_client_settings)
endforeach()
# These objects have the functions in the order VC7.1 gives without a
# precompiled header (it emits the headers' inline functions first then).
set(_pch_sources ${SAMP_CLIENT_SOURCES} ${SAMP_CLIENT_DXUT_SOURCES})
list(REMOVE_ITEM _pch_sources scoreboard.cpp dialog.cpp downloadwindow.cpp gui.cpp)
samp_vc71_precompile(samp_client_pch dxstdafx.h FORCED ${_pch_sources})

# Sources sa-mp.vcproj builds with InlineFunctionExpansion="1" (/Ob1), chosen
# per object by comparison with the official functions.
set_property(SOURCE
    audiostream.cpp config.cpp d3dhook/screenshot.cpp d3dhook/IDirect3DDevice9Hook.cpp dialog.cpp dllmain.cpp downloadwindow.cpp
    deathwindow.cpp filechecks.cpp archivesha1.cpp filehooks.cpp gui.cpp KeyPair.cpp licenseplate.cpp menu.cpp
    objectedit.cpp objectmaterialtext.cpp
    anticheat.cpp fontrender.cpp game/animation.cpp net/textdrawpool.cpp
    game/actor.cpp game/building_removal.cpp game/custommodels.cpp
    game/modeltable.cpp game/object.cpp game/rwstuff.cpp game/task.cpp game/textdrawtexture.cpp game/textdraw.cpp
    game/modelcollision.cpp game/dfffile.cpp game/modelfile.cpp game/modelgeometry.cpp game/txdfile.cpp
    net/actorpool.cpp net/netauth.cpp net/pickuppool.cpp
    dxut/DXUTgui.cpp dxut/DXUTMesh.cpp dxut/DXUTmisc.cpp dxut/DXUTUniBuffer.cpp
    "${_samp_root}/third_party/dxut/DXUT.cpp"
    "${_samp_root}/third_party/dxut/DXUTenum.cpp"
    "${_samp_root}/third_party/dxut/DXUTSettingsDlg.cpp"
    APPEND PROPERTY COMPILE_OPTIONS /Ob1)

# The import libraries of the DLLs samp.dll imports from, with the functions it
# takes from each one (third_party/ports/vc71/lib).
# In the order of samp.dll's import directory, which follows the order of the
# import libraries on the link line (kernel32 and bass are placed below).
set(_samp_import_defs)
foreach(_name user32 comctl32 advapi32 gdi32 wsock32 winmm psapi ws2_32 crypt32 shell32 dsound)
    list(APPEND _samp_import_defs "${_samp_root}/third_party/ports/vc71/lib/${_name}.def")
endforeach()
set(_samp_import_libs)
foreach(_def IN LISTS _samp_import_defs)
    get_filename_component(_name "${_def}" NAME_WE)
    samp_vc71_import_library(samp_import_${_name} "${_def}")
    list(APPEND _samp_import_libs samp_import_${_name})
endforeach()

# samp.dll's curl library carries the WS2_32, CRYPT32 and ADVAPI32 import
# members (archived into it): the linker pulls their thunks between the curl
# objects that call them.
foreach(_name ws2_32 crypt32 advapi32)
    set_property(TARGET samp_curl APPEND PROPERTY STATIC_LIBRARY_OPTIONS
        "$<TARGET_LINKER_FILE:samp_import_${_name}>")
    add_dependencies(samp_curl samp_import_${_name})
endforeach()

string(REPLACE "/Include/" "/Lib/" _samp_winsdk_lib "${SAMP_WINSDK_INCLUDE}")

samp_vc71_resource_object(samp_client_dll "${CMAKE_CURRENT_SOURCE_DIR}/samp.rc")
# The objects in link order. Layout scaffolding: before each group stands an
# object with the group's .rdata COMDATs in samp.dll's order
# (tools/parity/mklayout.py); a group ends with a unit that has SEH scope
# tables, whose .rdata the linker places by object order only.
set(_samp_layout 0)
foreach(_target samp_client_net samp_client_pool samp_client_script samp_raknet_client samp_client_ui
        samp_dxutil samp_client_game samp_client_hook samp_client_ped samp_client_model samp_lzma
        samp_client_tail samp_client_pch)
    if(_target MATCHES "^samp_client_(net|pool|script|hook|ped|model)$")
        set(_samp_layout_object "${CMAKE_CURRENT_SOURCE_DIR}/parity/rdata_layout${_samp_layout}.obj")
        if(SAMP_PARITY_FILL AND EXISTS "${_samp_layout_object}")
            target_sources(samp_client_dll PRIVATE "${_samp_layout_object}")
        endif()
        math(EXPR _samp_layout "${_samp_layout} + 1")
    endif()
    target_sources(samp_client_dll PRIVATE $<TARGET_OBJECTS:${_target}>)
endforeach()

# The object libraries link every object, in this order, as samp.dll keeps
# functions nothing calls. curl (with zlib) is a static library: samp.dll
# links only the curl and zlib objects it references, in the order the linker
# pulls them, between the bass and ws2_32 import libraries. detours.lib comes
# in through detours.h's #pragma comment(lib), after the C runtime library.
target_link_libraries(samp_client_dll PRIVATE
    "${SAMP_DXSDK_LEGACY_DIR}/Lib/x86/d3dx9.lib"
    samp_import_user32 samp_import_comctl32 samp_import_advapi32
    kernel32.lib
    samp_import_gdi32 samp_import_wsock32 samp_import_winmm samp_import_psapi
    "${_samp_root}/third_party/bass/bass.lib"
    # (dxguid's GUIDs precede curl's data in .rdata)
    "${SAMP_DXSDK_LEGACY_DIR}/Lib/x86/dxguid.lib"
    samp::curl
    samp_import_ws2_32 samp_import_crypt32 samp_import_shell32 samp_import_dsound
    "${_samp_winsdk_lib}/um/x86/uuid.lib"
)
# samp.dll's CodeView record names the PDB of the original build tree; its
# length sets where .rdata$r, .xdata$x and the import tables start.
set(SAMP_PDB_DIR "c:/sampcvs/main/saco/Release" CACHE PATH "Directory of samp.pdb")
# (on a macOS host it is a folder of the Wine prefix's C: drive, which
# tools/macos/wine_tool.py creates)
if(CMAKE_HOST_WIN32)
    file(MAKE_DIRECTORY "${SAMP_PDB_DIR}")
endif()
set_target_properties(samp_client_dll PROPERTIES PDB_NAME samp PDB_OUTPUT_DIRECTORY "${SAMP_PDB_DIR}")
# (again after CMake's own /pdb, which spells the drive in capitals)
if(CMAKE_HOST_WIN32)
    file(TO_NATIVE_PATH "${SAMP_PDB_DIR}/samp.pdb" _samp_pdb)
else()
    # (a macOS host's TO_NATIVE_PATH splits "c:/..." at the colon)
    string(REPLACE "/" "\\" _samp_pdb "${SAMP_PDB_DIR}/samp.pdb")
endif()
target_link_options(samp_client_dll PRIVATE "/PDB:${_samp_pdb}")
target_link_options(samp_client_dll PRIVATE
    "/LIBPATH:${_samp_root}/third_party/detours"
    /DEBUG
    /OPT:NOREF
    # The functions in samp.dll's order (tools/parity/mkorder.py).
    "/ORDER:@${CMAKE_CURRENT_SOURCE_DIR}/samp.order"
    # The library members in samp.dll's pull order (tools/parity/mkinclude.py).
    "@${CMAKE_CURRENT_SOURCE_DIR}/samp.include"
    # samp.dll carries a PE checksum.
    /RELEASE
    "/MAP:$<TARGET_FILE_DIR:samp_client_dll>/samp.map"
)
set_target_properties(samp_client_dll PROPERTIES
    LINK_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/samp.order;${CMAKE_CURRENT_SOURCE_DIR}/samp.include"
    OUTPUT_NAME samp
    PREFIX ""
    LINKER_LANGUAGE CXX
)

# The parity build takes samp.dll's link-time header fields (time stamp, PDB
# GUID, Rich header, checksum) from tools/parity/stamp.py, before the deploy.
if(SAMP_PARITY_FILL)
    find_package(Python3 COMPONENTS Interpreter QUIET)
    if(Python3_Interpreter_FOUND)
        # samp.order places the local statics of the scroll bar and the frame timer.
        add_custom_command(TARGET samp_client_dll PRE_LINK
            COMMAND Python3::Interpreter -I "${_samp_root}/src/client/parity/extern_statics.py"
                "$<FILTER:$<TARGET_OBJECTS:samp_client_game>,INCLUDE,DXUTgui>"
                "$<FILTER:$<TARGET_OBJECTS:samp_client_tail>,INCLUDE,/main[.]cpp>"
            COMMAND Python3::Interpreter -I "${_samp_root}/src/client/parity/drop_inlined.py"
                "$<TARGET_OBJECTS:samp_client_game>"
                "$<TARGET_OBJECTS:samp_client_ped>"
                "$<TARGET_OBJECTS:samp_client_model>"
            COMMAND Python3::Interpreter -I "${_samp_root}/src/client/parity/order_handlers.py"
                "$<FILTER:$<TARGET_OBJECTS:samp_client_model>,INCLUDE,modelcollision>"
            COMMAND_EXPAND_LISTS
            VERBATIM
        )
        add_custom_command(TARGET samp_client_dll POST_BUILD
            COMMAND Python3::Interpreter -I "${_samp_root}/tools/parity/stamp.py" "$<TARGET_FILE:samp_client_dll>"
            VERBATIM
        )
    endif()
endif()

add_custom_command(TARGET samp_client_dll POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${_samp_root}/third_party/bass/bass.dll"
        "$<TARGET_FILE_DIR:samp_client_dll>/bass.dll"
    COMMAND ${CMAKE_COMMAND}
        "-Dsource=${_samp_root}/third_party/bass/bass.dll"
        "-Ddestination=${SAMP_CLONE_DIR}/bass.dll"
        -P "${PROJECT_SOURCE_DIR}/cmake/deploy_binary.cmake"
    VERBATIM
)
samp_deploy(samp_client_dll samp.dll)

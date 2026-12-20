# RakNet, the transport of both SA-MP binaries: the client links it today and
# the server's transport moves onto it.  Function bodies that match an

#
# The original VS2003 solution built RakNet.lib from third-party\RakNet\Source
# and exposed its headers through third-party\RakNet\Include.  That directory
# transferred empty, so the lists below record what the shipped project
# compiled, exactly as it named them.  Every entry is guarded by EXISTS: the
# target only appears once the RakNet 3.x sources are placed here, and a
# checkout without them still configures and builds the other 63 units.
#
# The transferred client needs the 3.x API -- RakClientInterface,
# RakNetworkFactory, NetworkTypes -- which RakNet 4.x deleted.

set(SAMP_RAKNET_SOURCES
    Source/AsynchronousFileIO.cpp
    Source/BitStream.cpp
    Source/CheckSum.cpp
    Source/CommandParserInterface.cpp
    Source/ConnectionGraph.cpp
    Source/ConsoleServer.cpp
    Source/DS_ByteQueue.cpp
    Source/DS_HuffmanEncodingTree.cpp
    Source/DS_Table.cpp
    Source/DataBlockEncryptor.cpp
    Source/DataCompressor.cpp
    Source/DirectoryDeltaTransfer.cpp
    Source/EmailSender.cpp
    Source/EncodeClassName.cpp
    Source/ExtendedOverlappedPool.cpp
    Source/FileList.cpp
    Source/FileListTransfer.cpp
    Source/FileOperations.cpp
    Source/FullyConnectedMesh.cpp
    Source/GetTime.cpp
    Source/InternalPacketPool.cpp
    Source/LightweightDatabaseClient.cpp
    Source/LightweightDatabaseCommon.cpp
    Source/LogCommandParser.cpp
    Source/LinuxStrings.cpp
    Source/NatPunchthrough.cpp
    Source/NetworkIDGenerator.cpp
    Source/NetworkTypes.cpp
    Source/PacketConsoleLogger.cpp
    Source/PacketFileLogger.cpp
    Source/PacketLogger.cpp
    Source/PluginInterface.cpp
    Source/RPCMap.cpp
    Source/RakClient.cpp
    Source/RakNetCommandParser.cpp
    Source/RakNetStatistics.cpp
    Source/RakNetTransport.cpp
    Source/RakNetworkFactory.cpp
    Source/RakPeer.cpp
    Source/RakSleep.cpp
    Source/Rand.cpp
    Source/ReliabilityLayer.cpp
    Source/Router.cpp
    Source/SHA1.cpp
    Source/SimpleMutex.cpp
    Source/SocketLayer.cpp
    Source/StringCompressor.cpp
    Source/StringTable.cpp
    Source/SystemAddressList.cpp
    Source/SystemDatabaseClient.cpp
    Source/SystemDatabaseServer.cpp
    Source/TCPInterface.cpp
    Source/TEABlockEncryptor.cpp
    Source/TableSerializer.cpp
    Source/TelnetTransport.cpp
    Source/lightweightdatabaseserver.cpp
    Source/replicamanager.cpp
    Source/rijndael.cpp
    Source/rakserver.cpp
    Source/_findfirst.cpp
)

set(_samp_raknet_found "")
set(_samp_raknet_missing "")
foreach(_source IN LISTS SAMP_RAKNET_SOURCES)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${_source}")
        list(APPEND _samp_raknet_found "${_source}")
    else()
        list(APPEND _samp_raknet_missing "${_source}")
    endif()
endforeach()

if(_samp_raknet_found AND _samp_raknet_missing)
    message(FATAL_ERROR "Incomplete RakNet source tree: ${_samp_raknet_missing}")
endif()
if(_samp_raknet_found)
  # samp_raknet is the server's build; samp_raknet_client is the same source
  # with samp.dll's packed RakNetStatisticsStruct (RakNetStatistics.h).
  # The VC2003 build (samp.dll) has only the client's.
  if(SAMP_VC71)
    set(_samp_raknet_targets samp_raknet_client)
  else()
    set(_samp_raknet_targets samp_raknet samp_raknet_client)
  endif()
  foreach(_samp_raknet_target IN LISTS _samp_raknet_targets)
    if(_samp_raknet_target STREQUAL "samp_raknet_client")
      set(_samp_raknet_client_sources ${_samp_raknet_found})
      if(SAMP_VC71)
        # samp.dll links its RakNet objects in case-insensitive name order,
        # after its own datagram encoder unit.
        list(SORT _samp_raknet_client_sources CASE INSENSITIVE)
        list(INSERT _samp_raknet_client_sources 0 Source/DatagramEncoder.cpp)
      endif()
      add_library(${_samp_raknet_target} ${SAMP_DLL_LIBRARY_TYPE} ${_samp_raknet_client_sources})
    else()
      add_library(${_samp_raknet_target} STATIC ${_samp_raknet_found})
    endif()

    # The 3.x sources are 2007-era and compile as shipped: the project-wide
    # warning level and conformance mode are reverted and the safe-CRT
    # annotations disabled, so their original behaviour is preserved.
    target_include_directories(${_samp_raknet_target} PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/Include"
        "${CMAKE_CURRENT_SOURCE_DIR}/Source"
    )
    # SA-MP's server-side auth challenge (RakPeer::OnConnectionRequest) reads
    # the official auth-key table, which lives with the protocol headers.
    target_include_directories(${_samp_raknet_target} PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/../protocol/include"
    )

    if(MSVC)
        target_compile_definitions(${_samp_raknet_target} PRIVATE
            _CRT_SECURE_NO_DEPRECATE
            _CRT_NONSTDC_NO_DEPRECATE
            WIN32
            _LIB
        )
        target_compile_definitions(${_samp_raknet_target} PRIVATE _ITERATOR_DEBUG_LEVEL=0)
    endif()
    if(SAMP_VC71)
        target_compile_options(${_samp_raknet_target} PRIVATE /w /Ob1)
    else()
        if(MSVC)
            target_compile_options(${_samp_raknet_target} PRIVATE /w /permissive /MP4)
        endif()
        if(WIN32)
            target_link_libraries(${_samp_raknet_target} PUBLIC ws2_32)
        endif()
        target_compile_features(${_samp_raknet_target} PRIVATE cxx_std_20)
    endif()
    set_target_properties(${_samp_raknet_target} PROPERTIES POSITION_INDEPENDENT_CODE ON)
  endforeach()
  target_compile_definitions(samp_raknet_client PUBLIC SAMP_RAKNET_PACKED_STATISTICS)
  # samp.dll's own RakNet build choices (ReliabilityLayer resend tree and

  target_compile_definitions(samp_raknet_client PUBLIC SAMP_RAKNET_CLIENT)
  # samp.dll encodes outgoing datagrams in a unit of its own.
  if(NOT SAMP_VC71)
    target_sources(samp_raknet_client PRIVATE Source/DatagramEncoder.cpp)
  endif()
  # samp.dll compiled RakNet with the client's 1-byte packing (sa-mp.vcproj
  # /Zp1): its internal classes have the packed layout the client code shares.
  if(MSVC)
    target_compile_options(samp_raknet_client PRIVATE /Zp1)
    # Function-level linking, as sa-mp.vcproj's /Gy: samp.order places RakNet's
    # functions between the client units.
    if(SAMP_VC71)
        target_compile_options(samp_raknet_client PRIVATE /Gy)
    endif()
    # The current Windows SDK asserts on /Zp1 unless this is defined.
    target_compile_definitions(samp_raknet_client PRIVATE WINDOWS_IGNORE_PACKING_MISMATCH)
  endif()
  if(TARGET samp_raknet)
    add_library(samp::raknet ALIAS samp_raknet)
  endif()
  add_library(samp::raknet_client ALIAS samp_raknet_client)
endif()

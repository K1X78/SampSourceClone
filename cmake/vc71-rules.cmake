# Rules for the Visual C++ Toolkit 2003 (vc71-toolchain.cmake): it has no lib.exe,
# so static libraries are made with link /lib.
foreach(_samp_lang C CXX)
    set(CMAKE_${_samp_lang}_CREATE_STATIC_LIBRARY
        "<CMAKE_LINKER> /lib /nologo <LINK_FLAGS> /out:<TARGET> <OBJECTS>")
endforeach()

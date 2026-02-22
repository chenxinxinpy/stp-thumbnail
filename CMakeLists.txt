cmake_minimum_required(VERSION 3.16)
project(STPThumbnailHandler VERSION 1.0.0 LANGUAGES CXX)

# Windows-specific settings
if(WIN32)
    add_definitions(-D_WIN32_WINNT=0x0601)
    add_definitions(-DWINVER=0x0601)
    add_definitions(-DNOMINMAX)
    add_definitions(-D_CRT_SECURE_NO_WARNINGS)
    add_definitions(-DUNICODE -D_UNICODE)
endif()

# C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Output directory
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# OpenCascade path - new installation
set(OCCT_ROOT "C:/opencascade/opencascade-7.9.3-vc14-64")
set(OPENCASCADE_INCLUDE_DIR "${OCCT_ROOT}/inc")
set(OPENCASCADE_LIB_DIR "${OCCT_ROOT}/win64/vc14/lib")

# Find OpenCascade using CMake config
find_package(OpenCASCADE QUIET)

# If not found, use manual paths
if(NOT OpenCASCADE_FOUND)
    message(STATUS "Using manual OpenCascade paths")
endif()

# Required OpenCascade libraries for STEP reading and rendering
set(OCCT_LIBS
    TKernel
    TKMath
    TKG3d
    TKG2d
    TKGeomBase
    TKGeomAlgo
    TKTopAlgo
    TKTopTest
    TKBRep
    TKBin
    TKCAF
    TKXCAF
    TKLCAF
    TKRWMesh
    TKDESTEP
    TKDEIGES
    TKDESTL
    TKDEVRML
    TKDE
    TKMesh
    TKOpenGl
    TKV3d
    TKXSBase
    TKService
    TKHLR
    TKOffset
    TKPrim
    TKBool
    TKFillet
    TKShHealing
    TKStd
    TKStdL
)

# Add library search path FIRST
link_directories(${OPENCASCADE_LIB_DIR})

# Source files - switch between simple and full version
set(SIMPLE_BUILD OFF)  # Use Python backend for STEP rendering

# Use static CRT to avoid DLL dependencies
set(CompilerFlags CMAKE_CXX_FLAGS_RELEASE CMAKE_CXX_FLAGS_DEBUG CMAKE_C_FLAGS_RELEASE CMAKE_C_FLAGS_DEBUG)
foreach(flag ${CompilerFlags})
  string(REPLACE "/MD" "/MT" ${flag} "${${flag}}")
endforeach()

# Always use StepThumbnailProvider for rendering logic
# But OpenCascade support depends on SIMPLE_BUILD
if(SIMPLE_BUILD)
    set(SOURCES
        src/StepThumbnailProvider.cpp
        src/DllMain.cpp
    )
    set(HEADERS
        src/StepThumbnailProvider.h
        src/ComPtr.h
    )
else()
    set(SOURCES
        src/StepThumbnailProvider.cpp
        src/StepRenderer.cpp
        src/DllMain.cpp
    )
    set(HEADERS
        src/StepThumbnailProvider.h
        src/StepRenderer.h
        src/ComPtr.h
    )
endif()

# Add OpenCascade libraries ONLY if not using simple build
if(NOT SIMPLE_BUILD)
    set(OCCT_LIBS_LINK ${OCCT_LIBS})
    set(OCCT_INCLUDE ${OPENCASCADE_INCLUDE_DIR})
    add_definitions(-DUSE_OPENCASCADE)
else()
    set(OCCT_LIBS_LINK)
    set(OCCT_INCLUDE)
endif()

# Create DLL
add_library(STPThumbnailHandler SHARED ${SOURCES} ${HEADERS})

# Add DEF file for exports using linker flags
set_target_properties(STPThumbnailHandler PROPERTIES
    LINK_FLAGS "/DEF:C:/Users/cxxyt/project/stpyulan/src/STPThumbnailHandler.def"
)

# Add delay-load for OpenCascade DLLs if not simple build
if(NOT SIMPLE_BUILD)
    # Delay-load OpenCascade DLLs - won't fail if not found
    set_target_properties(STPThumbnailHandler PROPERTIES
        LINK_FLAGS "/DEF:C:/Users/cxxyt/project/stpyulan/src/STPThumbnailHandler.def /DELAYLOAD:TKernel.dll /DELAYLOAD:TKMath.dll /DELAYLOAD:TKG3d.dll /DELAYLOAD:TKG2d.dll /DELAYLOAD:TKGeomBase.dll /DELAYLOAD:TKGeomAlgo.dll /DELAYLOAD:TKTopAlgo.dll /DELAYLOAD:TKBRep.dll /DELAYLOAD:TKDESTEP.dll"
    )
endif()

# Include directories
target_include_directories(STPThumbnailHandler PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${OCCT_INCLUDE}
)

# Link libraries
target_link_libraries(STPThumbnailHandler PRIVATE
    ${OCCT_LIBS_LINK}
    kernel32.lib
    user32.lib
    gdi32.lib
    msimg32.lib
    ole32.lib
    oleaut32.lib
    shlwapi.lib
    uuid.lib
)

# Add library search path
link_directories(${OPENCASCADE_LIB_DIR})

# Preprocessor definitions
target_compile_definitions(STPThumbnailHandler PRIVATE
    _USRDLL
    STPTHUMBHANDLER_EXPORTS
    WIN32
)

# Install rules
install(TARGETS STPThumbnailHandler
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
)

# Copy to system directory for testing (requires admin)
install(CODE "message(STATUS 'To register the shell extension, run: register.bat')")

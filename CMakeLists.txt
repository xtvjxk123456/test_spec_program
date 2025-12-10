cmake_minimum_required(VERSION 3.15)
project(LiquidMayaSimplified VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Build configuration options
option(BUILD_MAYA2022 "Build for Maya 2022" ON)
option(BUILD_MAYA2023 "Build for Maya 2023" ON)
option(BUILD_MAYA2024 "Build for Maya 2024" ON)
option(BUILD_TESTS "Build unit tests" ON)
option(BUILD_EXAMPLES "Build example scenes" ON)

# Set build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Compiler-specific options
if(MSVC)
    add_compile_options(/W4 /WX)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
    # Multi-threaded DLL for Maya compatibility
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /MD")
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /MDd")
else()
    add_compile_options(-Wall -Wextra -Werror -fPIC)
    set(CMAKE_POSITION_INDEPENDENT_CODE ON)
endif()

# Common definitions
add_compile_definitions(
    LIQUIDMAYA_VERSION_MAJOR=${PROJECT_VERSION_MAJOR}
    LIQUIDMAYA_VERSION_MINOR=${PROJECT_VERSION_MINOR}
    LIQUIDMAYA_VERSION_PATCH=${PROJECT_VERSION_PATCH}
    REQUIRE_IOSTREAM
)

# Maya 2022 configuration
if(BUILD_MAYA2022)
    set(MAYA2022_VERSION "2022")
    set(MAYA2022_ROOT_DIR "$ENV{MAYA2022_ROOT_DIR}" CACHE PATH "Maya 2022 root directory")
    if(NOT MAYA2022_ROOT_DIR)
        set(MAYA2022_ROOT_DIR "C:/Program Files/Autodesk/Maya2022")
    endif()

    set(MAYA2022_INCLUDE_DIR "${MAYA2022_ROOT_DIR}/include")
    set(MAYA2022_LIB_DIR "${MAYA2022_ROOT_DIR}/lib")

    # Check if Maya 2022 exists
    if(EXISTS "${MAYA2022_INCLUDE_DIR}/maya/MFn.h")
        message(STATUS "Maya 2022 found at: ${MAYA2022_ROOT_DIR}")
        set(MAYA2022_FOUND TRUE)
    else()
        message(WARNING "Maya 2022 not found at: ${MAYA2022_ROOT_DIR}")
        set(MAYA2022_FOUND FALSE)
    endif()
endif()

# Maya 2023 configuration
if(BUILD_MAYA2023)
    set(MAYA2023_VERSION "2023")
    set(MAYA2023_ROOT_DIR "$ENV{MAYA2023_ROOT_DIR}" CACHE PATH "Maya 2023 root directory")
    if(NOT MAYA2023_ROOT_DIR)
        set(MAYA2023_ROOT_DIR "C:/Program Files/Autodesk/Maya2023")
    endif()

    set(MAYA2023_INCLUDE_DIR "${MAYA2023_ROOT_DIR}/include")
    set(MAYA2023_LIB_DIR "${MAYA2023_ROOT_DIR}/lib")

    # Check if Maya 2023 exists
    if(EXISTS "${MAYA2023_INCLUDE_DIR}/maya/MFn.h")
        message(STATUS "Maya 2023 found at: ${MAYA2023_ROOT_DIR}")
        set(MAYA2023_FOUND TRUE)
    else()
        message(WARNING "Maya 2023 not found at: ${MAYA2023_ROOT_DIR}")
        set(MAYA2023_FOUND FALSE)
    endif()
endif()

# Maya 2024 configuration
if(BUILD_MAYA2024)
    set(MAYA2024_VERSION "2024")
    set(MAYA2024_ROOT_DIR "$ENV{MAYA2024_ROOT_DIR}" CACHE PATH "Maya 2024 root directory")
    if(NOT MAYA2024_ROOT_DIR)
        set(MAYA2024_ROOT_DIR "C:/Program Files/Autodesk/Maya2024")
    endif()

    set(MAYA2024_INCLUDE_DIR "${MAYA2024_ROOT_DIR}/include")
    set(MAYA2024_LIB_DIR "${MAYA2024_ROOT_DIR}/lib")

    # Check if Maya 2024 exists
    if(EXISTS "${MAYA2024_INCLUDE_DIR}/maya/MFn.h")
        message(STATUS "Maya 2024 found at: ${MAYA2024_ROOT_DIR}")
        set(MAYA2024_FOUND TRUE)
    else()
        message(WARNING "Maya 2024 not found at: ${MAYA2024_ROOT_DIR}")
        set(MAYA2024_FOUND FALSE)
    endif()
endif()

# Find Pixie renderer
set(PIXIE_ROOT_DIR "$ENV{PIXIE_ROOT_DIR}" CACHE PATH "Pixie renderer root directory")
if(NOT PIXIE_ROOT_DIR)
    set(PIXIE_ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/pixie")
endif()

set(PIXIE_INCLUDE_DIR "${PIXIE_ROOT_DIR}/include")
set(PIXIE_LIB_DIR "${PIXIE_ROOT_DIR}/lib")

if(EXISTS "${PIXIE_INCLUDE_DIR}/ri.h")
    message(STATUS "Pixie renderer found at: ${PIXIE_ROOT_DIR}")
    set(PIXIE_FOUND TRUE)
else()
    message(WARNING "Pixie renderer not found. RIB export will work but rendering will not.")
    set(PIXIE_FOUND FALSE)
endif()

# Function to create Maya plugin
function(create_maya_plugin VERSION)
    if(NOT MAYA${VERSION}_FOUND)
        return()
    endif()

    # Create plugin target
    add_library(liquidMaya${VERSION} SHARED)

    # Set plugin properties
    set_target_properties(liquidMaya${VERSION} PROPERTIES
        PREFIX ""
        OUTPUT_NAME "liquidMaya"
        SUFFIX ".mll"
        LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/maya${VERSION}"
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/maya${VERSION}"
        ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/maya${VERSION}"
    )

    # Include directories
    target_include_directories(liquidMaya${VERSION} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${MAYA${VERSION}_INCLUDE_DIR}
        ${PIXIE_INCLUDE_DIR}
    )

    # Link libraries
    target_link_libraries(liquidMaya${VERSION} PRIVATE
        OpenMaya
        OpenMayaAnim
        OpenMayaFX
        OpenMayaRender
        OpenMayaUI
    )

    if(PIXIE_FOUND)
        target_link_libraries(liquidMaya${VERSION} PRIVATE pixie)
        target_compile_definitions(liquidMaya${VERSION} PRIVATE HAVE_PIXIE_RENDERER)
    endif()

    # Version-specific definitions
    target_compile_definitions(liquidMaya${VERSION} PRIVATE
        MAYA_VERSION=${VERSION}
    )

    # Add sources
    target_sources(liquidMaya${VERSION} PRIVATE
        # Plugin source files will be added here
        ${CMAKE_CURRENT_SOURCE_DIR}/src/plugin/plugin_main.cpp
    )

    # Install plugin
    install(TARGETS liquidMaya${VERSION}
        LIBRARY DESTINATION "maya${VERSION}/plug-ins"
        RUNTIME DESTINATION "maya${VERSION}/plug-ins"
    )

    # Install shaders
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/pixie/shaders")
        install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/src/pixie/shaders/"
            DESTINATION "maya${VERSION}/liquidmaya/shaders"
        )
    endif()
endfunction()

# Create plugins for each Maya version
if(BUILD_MAYA2022)
    create_maya_plugin(2022)
endif()

if(BUILD_MAYA2023)
    create_maya_plugin(2023)
endif()

if(BUILD_MAYA2024)
    create_maya_plugin(2024)
endif()

# Add subdirectories
add_subdirectory(src)

# Tests
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# Print summary
message(STATUS "")
message(STATUS "LiquidMaya Simplified Configuration Summary:")
message(STATUS "  Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  Maya 2022: ${MAYA2022_FOUND} (${BUILD_MAYA2022})")
message(STATUS "  Maya 2023: ${MAYA2023_FOUND} (${BUILD_MAYA2023})")
message(STATUS "  Maya 2024: ${MAYA2024_FOUND} (${BUILD_MAYA2024})")
message(STATUS "  Pixie Renderer: ${PIXIE_FOUND}")
message(STATUS "  Build Tests: ${BUILD_TESTS}")
message(STATUS "")
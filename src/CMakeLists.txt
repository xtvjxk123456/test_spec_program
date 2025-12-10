# Source CMakeLists.txt

# Collect all source files
file(GLOB_RECURSE PLUGIN_SOURCES
    "plugin/*.cpp"
    "plugin/*.h"
)

file(GLOB_RECURSE PIXIE_SOURCES
    "pixie/*.cpp"
    "pixie/*.h"
)

file(GLOB_RECURSE MATERIAL_SOURCES
    "materials/*.cpp"
    "materials/*.h"
)

file(GLOB_RECURSE LIGHTING_SOURCES
    "lighting/*.cpp"
    "lighting/*.h"
)

file(GLOB_RECURSE RENDERING_SOURCES
    "rendering/*.cpp"
    "rendering/*.h"
)

# Create a common library with all source files
add_library(liquidmaya_common STATIC
    ${PLUGIN_SOURCES}
    ${PIXIE_SOURCES}
    ${MATERIAL_SOURCES}
    ${LIGHTING_SOURCES}
    ${RENDERING_SOURCES}
)

# Set common properties
target_include_directories(liquidmaya_common PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)

target_compile_definitions(liquidmaya_common PUBLIC
    # Add common definitions here
)

# Export symbols for Windows
if(WIN32)
    target_compile_definitions(liquidmaya_common PUBLIC
        _AFXDLL
        _MBCS
        NT_PLUGIN
        REQUIRE_IOSTREAM
    )
endif()
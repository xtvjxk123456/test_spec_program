# Tests CMakeLists.txt

# Find Google Test
find_package(GTest REQUIRED)
find_package(GMock REQUIRED)

# Create test directories
file(MAKE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/unit)
file(MAKE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/integration)

# Collect test sources
file(GLOB_RECURSE UNIT_TEST_SOURCES
    "unit/*.cpp"
)

file(GLOB_RECURSE INTEGRATION_TEST_SOURCES
    "integration/*.cpp"
)

# Create test executables
if(UNIT_TEST_SOURCES)
    add_executable(unit_tests ${UNIT_TEST_SOURCES})

    target_link_libraries(unit_tests
        PRIVATE
            liquidmaya_common
            GTest::gtest
            GTest::gmock
            ${MAYA_LIBRARY}
    )

    target_include_directories(unit_tests PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${MAYA_INCLUDE_DIR}
    )

    # Add test to CTest
    add_test(NAME UnitTests COMMAND unit_tests)

    # Enable coverage
    if(CMAKE_BUILD_TYPE STREQUAL "Debug" AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        target_compile_options(unit_tests PRIVATE --coverage)
        target_link_options(unit_tests PRIVATE --coverage)
    endif()
endif()

if(INTEGRATION_TEST_SOURCES)
    add_executable(integration_tests ${INTEGRATION_TEST_SOURCES})

    target_link_libraries(integration_tests
        PRIVATE
            liquidmaya_common
            GTest::gtest
            GTest::gmock
            ${MAYA_LIBRARY}
    )

    target_include_directories(integration_tests PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${MAYA_INCLUDE_DIR}
    )

    # Add test to CTest
    add_test(NAME IntegrationTests COMMAND integration_tests)

    # Enable coverage
    if(CMAKE_BUILD_TYPE STREQUAL "Debug" AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        target_compile_options(integration_tests PRIVATE --coverage)
        target_link_options(integration_tests PRIVATE --coverage)
    endif()
endif()
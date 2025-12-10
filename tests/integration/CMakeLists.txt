# Integration tests CMakeLists.txt

find_package(GTest REQUIRED)
find_package(GMock REQUIRED)

# Test sources
file(GLOB_RECURSE INTEGRATION_TEST_SOURCES
    "*.cpp"
)

# Create integration test executable
add_executable(integration_tests ${INTEGRATION_TEST_SOURCES})

target_include_directories(integration_tests PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${MAYA_INCLUDE_DIR}
)

target_link_libraries(integration_tests
    PRIVATE
        liquidmaya_common
        GTest::gtest
        GTest::gmock
        ${MAYA_LIBRARY}
)

# Add test to CTest
add_test(NAME IntegrationTests COMMAND integration_tests)

# Environment setup for Maya tests
set_tests_properties(IntegrationTests
    PROPERTIES
    ENVIRONMENT
        "MAYA_LOCATION=${MAYA_ROOT_DIR}"
        "LIQUID_MAYA_TEST_MODE=1"
)
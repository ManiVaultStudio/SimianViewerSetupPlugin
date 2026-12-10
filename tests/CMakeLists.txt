find_package(GTest CONFIG QUIET)
set(INSTALL_GTEST OFF CACHE BOOL "Disable installing test-only GoogleTest dependencies" FORCE)
set(INSTALL_GMOCK OFF CACHE BOOL "Disable installing test-only GoogleMock dependencies" FORCE)

if(NOT TARGET GTest::gtest_main)
    include(FetchContent)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_Declare(googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.15.2)
    FetchContent_MakeAvailable(googletest)
endif()

foreach(_gtest_target IN ITEMS gtest gtest_main gmock gmock_main)
    if(TARGET ${_gtest_target})
        set_target_properties(${_gtest_target} PROPERTIES FOLDER "CoreDependencies/GoogleTest")
    endif()
endforeach()

configure_file("${CMAKE_CURRENT_SOURCE_DIR}/../src/ActionConnections.json"
    "${CMAKE_CURRENT_BINARY_DIR}/ActionConnections.json" COPYONLY)
configure_file("${CMAKE_CURRENT_SOURCE_DIR}/../docs/PLUGIN_CONNECTIONS.md"
    "${CMAKE_CURRENT_BINARY_DIR}/PLUGIN_CONNECTIONS.md" COPYONLY)
add_executable(${PROJECT_NAME}UnitGTest SimianViewerSetupWorkflowGTest.cpp)
target_compile_features(${PROJECT_NAME}UnitGTest PRIVATE cxx_std_20)
target_link_libraries(${PROJECT_NAME}UnitGTest PRIVATE GTest::gtest_main)
if(MSVC)
    target_compile_options(${PROJECT_NAME}UnitGTest PRIVATE /EHsc)
endif()

foreach(_gtest_target IN ITEMS gtest gtest_main gmock gmock_main)
    if(TARGET ${_gtest_target})
        set_target_properties(${_gtest_target} PROPERTIES FOLDER "CoreDependencies/GoogleTest")
    endif()
endforeach()
target_compile_definitions(${PROJECT_NAME}UnitGTest PRIVATE
    SIMIAN_ACTION_CONNECTIONS_FILE="${CMAKE_CURRENT_BINARY_DIR}/ActionConnections.json"
    SIMIAN_CONNECTIONS_DOC_FILE="${CMAKE_CURRENT_BINARY_DIR}/PLUGIN_CONNECTIONS.md")
add_test(NAME ${PROJECT_NAME}UnitGTest COMMAND ${PROJECT_NAME}UnitGTest)
set_tests_properties(${PROJECT_NAME}UnitGTest PROPERTIES
    LABELS "unit;setup;${PROJECT_NAME}"
)

set_target_properties(${PROJECT_NAME}UnitGTest PROPERTIES FOLDER "Tests/${PROJECT_NAME}")
add_test(NAME ${PROJECT_NAME}StreamingApiLint
    COMMAND ${CMAKE_COMMAND}
        -DPLUGIN_NAME=${PROJECT_NAME}
        -P "${CMAKE_CURRENT_SOURCE_DIR}/../cmake/StreamingApiLint.cmake")
set_tests_properties(${PROJECT_NAME}StreamingApiLint PROPERTIES LABELS "lint;streaming;${PROJECT_NAME}")

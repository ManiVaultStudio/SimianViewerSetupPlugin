cmake_minimum_required(VERSION 3.22)

project(SimianViewerSetupPlugin LANGUAGES CXX)

set_property(GLOBAL PROPERTY USE_FOLDERS ON)
set(CMAKE_FOLDER "ViewPlugins/Setup")

find_package(Qt6 6.2 COMPONENTS Widgets Network WebEngineWidgets REQUIRED)
if(NOT TARGET ManiVault::Core)
    find_package(ManiVault COMPONENTS Core PointData ClusterData CONFIG REQUIRED)
endif()
mv_project_defaults()

file(READ "${CMAKE_CURRENT_SOURCE_DIR}/src/ActionConnections.json" SIMIAN_ACTION_CONNECTIONS_JSON)
file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/generated")
configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/src/ActionConnections.cpp.in"
    "${CMAKE_CURRENT_BINARY_DIR}/generated/ActionConnections.cpp"
    @ONLY
)

if(NOT DEFINED MV_BUILD_TESTING)
    option(MV_BUILD_TESTING "Build Simian Viewer setup tests" OFF)
endif()
if(MV_BUILD_TESTING AND NOT BUILD_TESTING)
    enable_testing()
endif()

set(PLUGIN_SOURCES
    src/SimianViewerSetupPlugin.h
    src/SimianViewerSetupPlugin.cpp
    src/SimianViewerSetupWorkflow.h
    src/SimianViewerSetupWorkflow.cpp
    "${CMAKE_CURRENT_BINARY_DIR}/generated/ActionConnections.cpp"
    PluginInfo.json
)

add_library(${PROJECT_NAME} SHARED ${PLUGIN_SOURCES})
target_include_directories(${PROJECT_NAME} PRIVATE "${ManiVault_INCLUDE_DIR}")
target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_20)
target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::Widgets Qt6::Network Qt6::WebEngineWidgets
    ManiVault::Core ManiVault::PointData ManiVault::ClusterData)
set_target_properties(${PROJECT_NAME} PROPERTIES AUTOMOC ON FOLDER "ViewPlugins/Setup")

install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION Plugins COMPONENT PLUGINS
    LIBRARY DESTINATION Plugins COMPONENT PLUGINS
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND "${CMAKE_COMMAND}"
        --install ${CMAKE_CURRENT_BINARY_DIR}
        --config $<CONFIGURATION>
        --prefix ${ManiVault_INSTALL_DIR}/$<CONFIGURATION>
    VERBATIM
)

mv_handle_plugin_config(${PROJECT_NAME} 0)

if(MV_BUILD_TESTING)
    add_subdirectory(tests)
endif()

# Use the shared tooltip presentation for readable titles and action help.
if(NOT TARGET QtTooltipKit::Tooltips)
    if(EXISTS "${CMAKE_CURRENT_LIST_DIR}/../qt-tooltip-kit/CMakeLists.txt")
        add_subdirectory("${CMAKE_CURRENT_LIST_DIR}/../qt-tooltip-kit" "${CMAKE_BINARY_DIR}/qt-tooltip-kit")
    else()
        set(QT_TOOLTIP_KIT_REPOSITORY "https://github.com/sbvis/qt-tooltip-kit.git" CACHE STRING "Qt Tooltip Kit repository")
        set(QT_TOOLTIP_KIT_REVISION "4940bfd0a17358a2b7e17e12d41688c22b9a9615" CACHE STRING "Qt Tooltip Kit commit")
        include(FetchContent)
        FetchContent_Declare(QtTooltipKit
            GIT_REPOSITORY "${QT_TOOLTIP_KIT_REPOSITORY}"
            GIT_TAG "${QT_TOOLTIP_KIT_REVISION}")
        FetchContent_MakeAvailable(QtTooltipKit)
    endif()
endif()
target_link_libraries(${PROJECT_NAME} PRIVATE QtTooltipKit::Tooltips)

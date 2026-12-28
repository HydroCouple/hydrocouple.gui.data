# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (c) 2026 Caleb Buahin. All rights reserved.
cmake_minimum_required(VERSION 3.21)
project(OpenSWMMData VERSION 0.2.0 LANGUAGES CXX)
if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build configuration" FORCE)
endif()
# Reuse the exact host SDK during a GUI source build. An independently configured
# plugin still consumes the installed package, including its compatibility checks.
if(TARGET OpenSWMMVis::Sdk)
    if(NOT COMMAND openswmmvis_add_extension OR
       NOT EXISTS "${OpenSWMMVisSdk_MANIFEST}")
        message(FATAL_ERROR "The parent SDK must provide openswmmvis_add_extension and OpenSWMMVisSdk_MANIFEST")
    endif()
    file(READ "${OpenSWMMVisSdk_MANIFEST}" _openswmm_data_sdk_manifest)
    string(JSON _openswmm_data_sdk_api GET "${_openswmm_data_sdk_manifest}" sdkApiVersion)
    if(_openswmm_data_sdk_api VERSION_LESS "1.14" OR
       NOT _openswmm_data_sdk_api VERSION_LESS "2.0")
        message(FATAL_ERROR "OpenSWMM Data requires GUI SDK 1.14 or a compatible later 1.x API")
    endif()
else()
    find_package(OpenSWMMVisSdk 1.14 CONFIG REQUIRED)
endif()
find_package(GDAL REQUIRED)
find_package(Qt6 REQUIRED COMPONENTS Svg)
# Two static libraries hold what the components share. Their classes end up in more than one
# loaded module, so nothing of them may be exported: see the visibility settings below.
add_library(openswmm_data_shell STATIC src/DataExtension.cpp src/DataExtension.hpp
    src/CommandIcons.cpp src/CommandIcons.hpp)
target_link_libraries(openswmm_data_shell PUBLIC OpenSWMMVis::Sdk PRIVATE Qt6::Svg)
add_library(openswmm_data_catalogue STATIC src/PreviewPanel.cpp src/PreviewPanel.hpp
    src/Catalog.cpp src/Catalog.hpp src/CatalogueFilter.cpp src/CatalogueFilter.hpp
    src/PayloadDownload.cpp src/PayloadDownload.hpp src/OperationProgress.hpp src/NetworkRetry.hpp)
target_link_libraries(openswmm_data_catalogue PUBLIC OpenSWMMVis::Sdk PRIVATE GDAL::GDAL)

# One module per data source, each with its own id, settings and release package.
openswmmvis_add_extension(openswmm_data_terrain
    ID org.hydrocouple.swmmvis.data.terrain CAPTION "Elevation data" VERSION ${PROJECT_VERSION}
    VENDOR "OpenSWMM" LICENSE "GPL-3.0-or-later"
    SOURCES src/TerrainExtension.cpp resources/openswmm_data_icons.qrc)
openswmmvis_add_extension(openswmm_data_usgs
    ID org.hydrocouple.swmmvis.data.usgs CAPTION "USGS observations" VERSION ${PROJECT_VERSION}
    VENDOR "OpenSWMM" LICENSE "GPL-3.0-or-later"
    SOURCES src/UsgsExtension.cpp resources/openswmm_data_icons.qrc)
openswmmvis_add_extension(openswmm_data_noaa
    ID org.hydrocouple.swmmvis.data.noaa CAPTION "Precipitation: NOAA Atlas 14 and design storms"
    VERSION ${PROJECT_VERSION} VENDOR "OpenSWMM" LICENSE "GPL-3.0-or-later"
    SOURCES src/NoaaExtension.cpp src/StormPanel.cpp src/StormPanel.hpp src/NoaaClient.cpp
            src/NoaaClient.hpp src/Precipitation.cpp src/Precipitation.hpp src/StandardStormCurves.hpp
            resources/openswmm_data_icons.qrc)
target_link_libraries(openswmm_data_terrain PRIVATE openswmm_data_shell openswmm_data_catalogue)
target_link_libraries(openswmm_data_usgs PRIVATE openswmm_data_shell openswmm_data_catalogue)
target_link_libraries(openswmm_data_noaa PRIVATE openswmm_data_shell)
set(OPENSWMM_DATA_MODULES openswmm_data_terrain openswmm_data_usgs openswmm_data_noaa)
set_target_properties(openswmm_data_shell openswmm_data_catalogue PROPERTIES
    AUTOMOC ON POSITION_INDEPENDENT_CODE ON)
set_target_properties(openswmm_data_shell openswmm_data_catalogue ${OPENSWMM_DATA_MODULES} PROPERTIES
    CXX_VISIBILITY_PRESET hidden VISIBILITY_INLINES_HIDDEN ON)
foreach(_module IN LISTS OPENSWMM_DATA_MODULES)
    target_compile_definitions(${_module} PRIVATE OPENSWMM_DATA_VERSION="${PROJECT_VERSION}")
    # A statically linked GDAL must stay private to each module, too.
    if(APPLE)
        target_link_options(${_module} PRIVATE "LINKER:-exported_symbol,_qt_plugin_*" "LINKER:-dead_strip")
    elseif(UNIX)
        target_link_options(${_module} PRIVATE "LINKER:--exclude-libs,ALL" "LINKER:--gc-sections")
    endif()
endforeach()
# Source consumers opt into these tests; a standalone Data build keeps them on.
option(OPENSWMM_DATA_BUILD_TESTS "Build offline catalog/geometry checks" ${PROJECT_IS_TOP_LEVEL})
if(OPENSWMM_DATA_BUILD_TESTS)
    find_package(Qt6 REQUIRED COMPONENTS Test)
    enable_testing()
    add_executable(test_precipitation tests/test_precipitation.cpp src/Precipitation.cpp)
    set_target_properties(test_precipitation PROPERTIES AUTOMOC ON)
    target_compile_features(test_precipitation PRIVATE cxx_std_20)
    target_include_directories(test_precipitation PRIVATE src)
    target_link_libraries(test_precipitation PRIVATE Qt6::Test)
    add_test(NAME data_precipitation COMMAND test_precipitation)
    add_executable(test_noaa_client tests/test_noaa_client.cpp src/NoaaClient.cpp src/NoaaClient.hpp
                                    src/Precipitation.cpp)
    set_target_properties(test_noaa_client PROPERTIES AUTOMOC ON)
    target_compile_features(test_noaa_client PRIVATE cxx_std_20)
    target_include_directories(test_noaa_client PRIVATE src)
    target_link_libraries(test_noaa_client PRIVATE OpenSWMMVis::Sdk Qt6::Test)
    add_test(NAME data_noaa_client COMMAND test_noaa_client)
    add_executable(test_stormpanel tests/test_stormpanel.cpp src/StormPanel.cpp src/StormPanel.hpp
                                  src/NoaaClient.cpp src/NoaaClient.hpp src/Precipitation.cpp)
    set_target_properties(test_stormpanel PROPERTIES AUTOMOC ON)
    target_compile_features(test_stormpanel PRIVATE cxx_std_20)
    target_include_directories(test_stormpanel PRIVATE src)
    target_link_libraries(test_stormpanel PRIVATE OpenSWMMVis::Sdk Qt6::Test)
    target_compile_definitions(test_stormpanel PRIVATE
        SDK_STORM_VERIFICATION_DIRECTORY="${PROJECT_SOURCE_DIR}/tests/verification/design_storms")
    add_test(NAME data_stormpanel COMMAND test_stormpanel)
    set_tests_properties(data_stormpanel PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen" TIMEOUT 90)
    add_executable(test_catalog tests/test_catalog.cpp src/Catalog.cpp)
    set_target_properties(test_catalog PROPERTIES AUTOMOC ON)
    target_compile_features(test_catalog PRIVATE cxx_std_20)
    target_include_directories(test_catalog PRIVATE src)
    target_link_libraries(test_catalog PRIVATE Qt6::Test GDAL::GDAL)
    add_test(NAME data_catalog COMMAND test_catalog)
    add_executable(test_preview tests/test_preview.cpp src/PreviewPanel.cpp src/PreviewPanel.hpp src/Catalog.cpp
                                src/CatalogueFilter.cpp src/PayloadDownload.cpp src/PayloadDownload.hpp)
    set_target_properties(test_preview PROPERTIES AUTOMOC ON)
    target_compile_features(test_preview PRIVATE cxx_std_20)
    target_include_directories(test_preview PRIVATE src)
    target_link_libraries(test_preview PRIVATE OpenSWMMVis::Sdk Qt6::Test GDAL::GDAL)
    target_compile_definitions(test_preview PRIVATE
        SDK_DATA_PREVIEW_VERIFICATION_DIRECTORY="${PROJECT_SOURCE_DIR}/tests/verification/extension_events_2026-10/ev5/preview")
    add_test(NAME data_preview COMMAND test_preview)
    set_tests_properties(data_preview PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen" TIMEOUT 60)
    add_executable(test_payload tests/test_payload.cpp src/PayloadDownload.cpp src/PayloadDownload.hpp src/Catalog.cpp)
    set_target_properties(test_payload PROPERTIES AUTOMOC ON)
    target_compile_features(test_payload PRIVATE cxx_std_20)
    target_include_directories(test_payload PRIVATE src)
    target_link_libraries(test_payload PRIVATE OpenSWMMVis::Sdk Qt6::Test GDAL::GDAL)
    target_compile_definitions(test_payload PRIVATE
        SDK_DATA_PAYLOAD_VERIFICATION_DIRECTORY="${PROJECT_SOURCE_DIR}/tests/verification/payload_downloads"
        SDK_DATA_PAYLOAD_FIXTURE_DIRECTORY="${PROJECT_SOURCE_DIR}/tests/data")
    add_test(NAME data_payload COMMAND test_payload)
    set_tests_properties(data_payload PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen" TIMEOUT 60)
    add_executable(test_commandicons tests/test_commandicons.cpp src/CommandIcons.cpp resources/openswmm_data_icons.qrc)
    set_target_properties(test_commandicons PROPERTIES AUTOMOC ON AUTORCC ON)
    target_compile_features(test_commandicons PRIVATE cxx_std_20)
    target_include_directories(test_commandicons PRIVATE src)
    target_link_libraries(test_commandicons PRIVATE Qt6::Widgets Qt6::Svg Qt6::Test)
    target_compile_definitions(test_commandicons PRIVATE
        SDK_DATA_ICON_VERIFICATION_DIRECTORY="${PROJECT_SOURCE_DIR}/tests/verification/plugin_ribbon_2026-10/icons")
    add_test(NAME data_command_icons COMMAND test_commandicons)
    set_tests_properties(data_command_icons PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen" TIMEOUT 30)
    # Loads the three built modules into one process, as SWMMVis does.
    add_executable(test_modules tests/test_modules.cpp)
    set_target_properties(test_modules PROPERTIES AUTOMOC ON)
    target_compile_features(test_modules PRIVATE cxx_std_20)
    target_link_libraries(test_modules PRIVATE OpenSWMMVis::Sdk Qt6::Test)
    target_compile_definitions(test_modules PRIVATE DATA_VERSION="${PROJECT_VERSION}"
        DATA_TERRAIN="$<TARGET_FILE:openswmm_data_terrain>" DATA_USGS="$<TARGET_FILE:openswmm_data_usgs>"
        DATA_NOAA="$<TARGET_FILE:openswmm_data_noaa>")
    add_dependencies(test_modules ${OPENSWMM_DATA_MODULES})
    add_test(NAME data_modules COMMAND test_modules)
    set_tests_properties(data_modules PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen" TIMEOUT 30)
    if(WIN32) # The offscreen platform finds no fonts there, so text would have no true width.
        set_property(TEST data_stormpanel data_preview data_payload data_command_icons data_modules
            APPEND PROPERTY ENVIRONMENT "QT_QPA_FONTDIR=$ENV{WINDIR}/Fonts")
    endif()
endif()

# Use the same docs/ working directory and HTML layout as the GUI.
find_package(Doxygen QUIET)
if(DOXYGEN_FOUND)
    if(PROJECT_IS_TOP_LEVEL)
        set(_openswmm_data_doc_target doc)
    else()
        set(_openswmm_data_doc_target openswmm_data_doc)
    endif()
    add_custom_target(${_openswmm_data_doc_target}
        COMMAND "${DOXYGEN_EXECUTABLE}" Doxyfile
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/docs"
        COMMENT "Generate the themed Data Sources reference"
        VERBATIM)
endif()

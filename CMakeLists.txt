# Copyright (c) 2026 Ian Pike.
# SPDX-License-Identifier: LicenseRef-Azoth-Public-1.0 OR LicenseRef-Azoth-Commercial
#
# Licensed under the Azoth Public License, Version 1.0 (the "License"). You may
# not use this file except in compliance with the License. You may obtain a copy
# of the License in LICENSES/LicenseRef-Azoth-Public-1.0.txt or in a LICENSE
# file at the root of the repository or package that contains this file.
#
# Unless a Commercial License covers it, copying, modifying, distributing,
# deploying, installing, or running this file, or Training an AI System on it,
# with notice of the License accepts the License as its Section 8 provides. The
# License allows noncommercial use only, requires everything built from this
# file, including trained models and their weights, to be shared under the
# License with its source, and forbids Military Use and License Washing. Text
# and data mining of this file is reserved under Section 11.5 of the License.
#
# This file is provided "AS IS", WITHOUT WARRANTY OF ANY KIND. See the License
# for the terms governing it.
#
# Commercial licensing: ianpike98cs@gmail.com.

cmake_minimum_required(VERSION 4.3)
project(AzothMutex VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(AZOTH_MUTEX_BUILD_TESTS "Build mutex tests" ${PROJECT_IS_TOP_LEVEL})

include(cmake/Sources.cmake)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../../cmake/__harness/InTree.cmake")
    include("${CMAKE_CURRENT_SOURCE_DIR}/../../cmake/__harness/InTree.cmake")
    azoth_package_sources(mutex)
else()
    include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/AzothPublicSources.cmake")
    azoth_public_sources(mutex)
endif()

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(AzothLibrary)
azoth_library_layout("${CMAKE_CURRENT_SOURCE_DIR}")

azoth_library_dependency(base AzothBase azoth::base)
azoth_library_dependency(core AzothCore azoth::core)
azoth_library_dependency(threads AzothThreads azoth::threads)

list(TRANSFORM AZOTH_MUTEX_SOURCES PREPEND "${AZOTH_LIBRARY_SOURCE_ROOT}/lib/src/")

azoth_library_linkage(_linkage)
add_library(azoth_mutex ${_linkage} ${AZOTH_MUTEX_SOURCES})
add_library(azoth::mutex ALIAS azoth_mutex)
azoth_library_headers(azoth_mutex "${AZOTH_LIBRARY_SOURCE_ROOT}" ${AZOTH_MUTEX_HEADERS})
target_link_libraries(azoth_mutex PUBLIC azoth::base PRIVATE azoth::core azoth::threads)
azoth_library_options(azoth_mutex AZOTH_MUTEX)

azoth_library_install(azoth_mutex AzothMutex mutex AzothBase AzothCore AzothThreads)
azoth_library_notices(AzothMutex "${AZOTH_LIBRARY_SOURCE_ROOT}" "${CMAKE_CURRENT_SOURCE_DIR}")

if(AZOTH_MUTEX_BUILD_TESTS)
    enable_testing()
    azoth_library_test_dependency()
    include(GoogleTest)
    list(TRANSFORM AZOTH_MUTEX_TESTS PREPEND "${AZOTH_LIBRARY_SOURCE_ROOT}/tests/")
    add_executable(azoth_mutex_tests ${AZOTH_MUTEX_TESTS})
    target_link_libraries(azoth_mutex_tests PRIVATE GTest::gtest_main azoth::mutex azoth::core)
    gtest_discover_tests(azoth_mutex_tests)
endif()

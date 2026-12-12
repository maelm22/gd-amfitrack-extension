# Use the same minimum version as godot-cpp.
cmake_minimum_required(VERSION 3.17)

project(
    godot-cpp-template
    VERSION 1.0
    DESCRIPTION "AMFITRACK GDExtension for Godot 4.5"
    HOMEPAGE_URL "https://github.com/enetheru/godot-cpp-template"
    LANGUAGES C CXX
)

set(LIBNAME "gd-amfitrack")
set(
    GODOT_PROJECT_DIR
    "project"
    CACHE STRING
    "The directory of a Godot project folder"
)

set(
    GODOTCPP_API_VERSION
    "4.5"
    CACHE STRING
    "Godot API version used to generate bindings"
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# C++17: nothing in the extension, the AMFITRACK SDK, or godot-cpp requires
# C++20, and Apple's libc++ has a broken <format> static_assert under
# -std=c++20 that breaks the macOS build (see SConstruct for details).
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Required when static dependencies are linked into a shared library,
# particularly on Linux and macOS.
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# Dependencies required by godot-cpp configuration.
find_package(Python3 3.4 REQUIRED)
find_program(GIT git REQUIRED)

# ---------------------------------------------------------------------------
# Initialise godot-cpp
# ---------------------------------------------------------------------------

if(NOT EXISTS "${CMAKE_CURRENT_LIST_DIR}/godot-cpp/src")
    message(NOTICE "godot-cpp bindings source not found")
    message(NOTICE "Initialising/updating the godot-cpp submodule...")

    execute_process(
        COMMAND
            "${GIT}"
            submodule
            update
            --init
            godot-cpp
        WORKING_DIRECTORY
            "${CMAKE_CURRENT_LIST_DIR}"
        COMMAND_ERROR_IS_FATAL ANY
    )
endif()

# ---------------------------------------------------------------------------
# Initialise AMFITRACK SDK and its nested HIDAPI submodule
# ---------------------------------------------------------------------------

set(
    AMFITRACK_SDK_DIR
    "${CMAKE_CURRENT_LIST_DIR}/Library/amfitrack_cpp_SDK"
)

if(NOT EXISTS "${AMFITRACK_SDK_DIR}/CMakeLists.txt")
    message(NOTICE "AMFITRACK SDK source not found")
    message(NOTICE "Initialising/updating the AMFITRACK SDK submodule...")

    execute_process(
        COMMAND
            "${GIT}"
            submodule
            update
            --init
            --recursive
            Library/amfitrack_cpp_SDK
        WORKING_DIRECTORY
            "${CMAKE_CURRENT_LIST_DIR}"
        COMMAND_ERROR_IS_FATAL ANY
    )
endif()

# The AMFITRACK repository contains HIDAPI as a nested submodule.
if(NOT EXISTS "${AMFITRACK_SDK_DIR}/lib/hidapi/CMakeLists.txt")
    message(NOTICE "AMFITRACK HIDAPI dependency not found")
    message(NOTICE "Initialising nested AMFITRACK submodules...")

    execute_process(
        COMMAND
            "${GIT}"
            submodule
            update
            --init
            --recursive
            Library/amfitrack_cpp_SDK
        WORKING_DIRECTORY
            "${CMAKE_CURRENT_LIST_DIR}"
        COMMAND_ERROR_IS_FATAL ANY
    )
endif()

# ---------------------------------------------------------------------------
# Third-party projects
# ---------------------------------------------------------------------------

add_subdirectory(godot-cpp SYSTEM)

# The AMFITRACK CMake project uses OUTPUT_PATH for its output directories.
# Give it a predictable build-tree location.
set(
    OUTPUT_PATH
    "${CMAKE_CURRENT_BINARY_DIR}/amfitrack-sdk-output"
)

add_subdirectory(
    "${AMFITRACK_SDK_DIR}"
    "${CMAKE_CURRENT_BINARY_DIR}/amfitrack-cpp-sdk"
)

# Make PIC explicit for the SDK target as an additional safeguard.
set_target_properties(
    Amfitrack_API
    PROPERTIES
        POSITION_INDEPENDENT_CODE ON
)

# ---------------------------------------------------------------------------
# godot-cpp utilities
# ---------------------------------------------------------------------------

file(
    MAKE_DIRECTORY
    "${CMAKE_CURRENT_BINARY_DIR}/godot-cpp/gen/include"
)

list(APPEND CMAKE_MODULE_PATH "${godot-cpp_SOURCE_DIR}/cmake")
include(GodotCPPModule)

get_target_property(
    GODOTCPP_SUFFIX
    godot::cpp
    GODOTCPP_SUFFIX
)

get_target_property(
    GODOTCPP_PLATFORM
    godot::cpp
    GODOTCPP_PLATFORM
)

# ---------------------------------------------------------------------------
# GDExtension target
# ---------------------------------------------------------------------------

set(GDEXTENSION_SOURCES
    src/register_types.cpp
    src/register_types.h
    src/Origin/amfi_track_origin.h
        src/Node/amfi_track_node.h
        src/Node/amfi_track_node.cpp
        src/Variables/variables.h
        src/Variables/variables.cpp
)

# Include the implementation automatically if it exists.
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/Origin/amfi_track_origin.cpp")
    list(APPEND GDEXTENSION_SOURCES
        src/Origin/amfi_track_origin.cpp
    )
endif()

add_library(
    ${LIBNAME}
    SHARED
    ${GDEXTENSION_SOURCES}
)

target_compile_features(
    ${LIBNAME}
    PRIVATE
        cxx_std_17
)

# The SDK currently does not publish all of its include paths as PUBLIC
# usage requirements, so expose the required directories to this target.
target_include_directories(
    ${LIBNAME}
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
        "${AMFITRACK_SDK_DIR}"
        "${AMFITRACK_SDK_DIR}/src"
        "${AMFITRACK_SDK_DIR}/lib/amfiprotapi"
        "${AMFITRACK_SDK_DIR}/lib/lib_crc"
        "${AMFITRACK_SDK_DIR}/lib/lib_generic_parameter"
        "${AMFITRACK_SDK_DIR}/lib/lib_macro"
        "${AMFITRACK_SDK_DIR}/lib/lib_queue"
)

target_link_libraries(
    ${LIBNAME}
    PRIVATE
        godot::cpp
        Amfitrack_API
)

# ---------------------------------------------------------------------------
# Godot documentation
# ---------------------------------------------------------------------------

file(
    GLOB_RECURSE DOC_XML
    LIST_DIRECTORIES NO
    CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/doc_classes/*.xml"
)

if(DOC_XML)
    if(GODOTCPP_TARGET MATCHES "editor|template_debug")
        target_doc_sources(${LIBNAME} "${DOC_XML}")
    endif()
endif()

# ---------------------------------------------------------------------------
# Output configuration
# ---------------------------------------------------------------------------

set_target_properties(
    ${LIBNAME}
    PROPERTIES
        CXX_STANDARD 17
        CXX_STANDARD_REQUIRED ON
        CXX_EXTENSIONS OFF

        # Prevent MSVC from adding an additional Debug or Release directory.
        RUNTIME_OUTPUT_DIRECTORY
            "$<1:${PROJECT_SOURCE_DIR}/bin/${GODOTCPP_PLATFORM}>"

        LIBRARY_OUTPUT_DIRECTORY
            "$<1:${PROJECT_SOURCE_DIR}/bin/${GODOTCPP_PLATFORM}>"

        PREFIX ""
        OUTPUT_NAME "${LIBNAME}${GODOTCPP_SUFFIX}"
)

# ---------------------------------------------------------------------------
# Copy extension into the Godot project
# ---------------------------------------------------------------------------

set(
    GODOT_PROJECT_BINARY_DIR
    "${PROJECT_SOURCE_DIR}/${GODOT_PROJECT_DIR}/bin/${GODOTCPP_PLATFORM}"
)

add_custom_command(
    TARGET ${LIBNAME}
    POST_BUILD

    COMMAND
        "${CMAKE_COMMAND}"
        -E
        make_directory
        "${GODOT_PROJECT_BINARY_DIR}"

    COMMAND
        "${CMAKE_COMMAND}"
        -E
        copy_if_different
        "$<TARGET_FILE:${LIBNAME}>"
        "${GODOT_PROJECT_BINARY_DIR}/$<TARGET_FILE_NAME:${LIBNAME}>"

    COMMENT
        "Copying ${LIBNAME} into the Godot project"
)

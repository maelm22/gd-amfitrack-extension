#!/usr/bin/env python

import os
import sys

from methods import print_error

libname = "gd-amfitrack"
projectdir = "project"

amfitrack_dir = os.path.join(
    "Library",
    "amfitrack_cpp_SDK",
)

hidapi_dir = os.path.join(
    amfitrack_dir,
    "drv",
    "drv_USB",
    "hidapi",
)

localEnv = Environment(
    tools=["default"],
    PLATFORM="",
)

# Build profiles can reduce godot-cpp compilation time.
# localEnv["build_profile"] = "build_profile.json"

customs = ["custom.py"]
customs = [os.path.abspath(path) for path in customs]

opts = Variables(customs, ARGUMENTS)
opts.Update(localEnv)

Help(opts.GenerateHelpText(localEnv))

env = localEnv.Clone()

# ---------------------------------------------------------------------------
# Validate submodules
# ---------------------------------------------------------------------------

if not (
    os.path.isdir("godot-cpp")
    and os.listdir("godot-cpp")
):
    print_error(
        """godot-cpp is not available.

Run:

    git submodule update --init --recursive
"""
    )
    sys.exit(1)

if not os.path.isfile(
    os.path.join(amfitrack_dir, "Amfitrack.cpp")
):
    print_error(
        """The AMFITRACK SDK was not found.

Expected:

    Library/amfitrack_cpp_SDK/Amfitrack.cpp

Run:

    git submodule update --init --recursive
"""
    )
    sys.exit(1)

if not os.path.isfile(
    os.path.join(hidapi_dir, "hidapi", "hidapi.h")
):
    print_error(
        """The HIDAPI nested submodule was not found.

Run:

    git submodule update --init --recursive
"""
    )
    sys.exit(1)

# ---------------------------------------------------------------------------
# Configure godot-cpp
# ---------------------------------------------------------------------------

env = SConscript(
    "godot-cpp/SConstruct",
    {
        "api_version": "4.5",
        "env": env,
        "customs": customs,
    },
)

# ---------------------------------------------------------------------------
# Build diagnostics
# ---------------------------------------------------------------------------

print("Platform: {}".format(env["platform"]))
print("Target: {}".format(env["target"]))
print("Architecture: {}".format(env.get("arch", "unknown")))
print("C compiler: {}".format(env.subst("$CC")))
print("C++ compiler: {}".format(env.subst("$CXX")))

# ---------------------------------------------------------------------------
# C++17
# ---------------------------------------------------------------------------
#
# Nothing in the extension, the AMFITRACK SDK, or godot-cpp requires C++20.
# godot-cpp's own SConstruct defaults to C++17, and Apple's libc++ has a
# broken static_assert in <format> headers when compiled with -std=c++20
# (sizeof(__parsed_specifications) evaluates to 14 instead of 16), which
# breaks the macOS build. C++17 avoids it.

cxx_command = os.path.basename(str(env.subst("$CXX"))).lower()
using_msvc = cxx_command in [
    "cl",
    "cl.exe",
    "clang-cl",
    "clang-cl.exe",
]

if using_msvc:
    env.AppendUnique(
        CXXFLAGS=[
            "/std:c++17",
            "/permissive-",
        ]
    )
else:
    env.AppendUnique(
        CXXFLAGS=[
            "-std=c++17",
        ]
    )

# ---------------------------------------------------------------------------
# AMFITRACK SDK compile definitions
# ---------------------------------------------------------------------------

# The SDK gates its USB backend and background-thread code paths behind
# these macros (its CMake project sets both as PUBLIC definitions with
# options ON by default). Without them <thread> is never included in
# Amfitrack.cpp and the USB driver is not wired in.
env.AppendUnique(
    CPPDEFINES=[
        "USE_USB",
        "USE_THREAD_BASED",
    ]
)

# ---------------------------------------------------------------------------
# Include directories
# ---------------------------------------------------------------------------

env.AppendUnique(
    CPPPATH=[
        "src",
        os.path.join("src", "Origin"),
        amfitrack_dir,
        os.path.join(amfitrack_dir, "src"),
        os.path.join(amfitrack_dir, "lib", "amfiprotapi"),
        os.path.join(amfitrack_dir, "lib", "lib_crc"),
        os.path.join(
            amfitrack_dir,
            "lib",
            "lib_generic_parameter",
        ),
        os.path.join(amfitrack_dir, "lib", "lib_fifo"),
        os.path.join(amfitrack_dir, "lib", "lib_log"),
        os.path.join(amfitrack_dir, "lib", "lib_time"),
        os.path.join(amfitrack_dir, "drv", "drv_USB"),
        os.path.join(hidapi_dir, "hidapi"),
    ]
)

# ---------------------------------------------------------------------------
# GDExtension sources
# ---------------------------------------------------------------------------

extension_sources = []
extension_sources += Glob("src/*.cpp")
extension_sources += Glob("src/Origin/*.cpp")
extension_sources += Glob("src/Node/*.cpp")
extension_sources += Glob("src/Variables/*.cpp")


if not extension_sources:
    print_error("No GDExtension source files were found under src/.")
    sys.exit(1)

origin_source = os.path.join(
    "src",
    "Origin",
    "amfi_track_origin.cpp",
)

if not os.path.isfile(origin_source):
    print_error(
        "Missing required source file: {}".format(origin_source)
    )
    sys.exit(1)

# ---------------------------------------------------------------------------
# AMFITRACK SDK sources
# ---------------------------------------------------------------------------

amfitrack_sources = [
    os.path.join(amfitrack_dir, "Amfitrack.cpp"),
    os.path.join(amfitrack_dir, "src", "Amfitrack_Devices.cpp"),
    os.path.join(amfitrack_dir, "src", "Amfitrack_Sensor.cpp"),
    os.path.join(amfitrack_dir, "src", "Amfitrack_Source.cpp"),
    os.path.join(amfitrack_dir, "src", "Amfitrack_callbacks.cpp"),
    os.path.join(amfitrack_dir, "src", "Amfitrack_config.cpp"),
    os.path.join(amfitrack_dir, "src", "Amfitrack_resetinfo.cpp"),
    os.path.join(amfitrack_dir, "src", "Amfitrack_task.cpp"),
    os.path.join(
        amfitrack_dir,
        "lib",
        "amfiprotapi",
        "lib_AmfiProt.cpp",
    ),
    os.path.join(
        amfitrack_dir,
        "lib",
        "amfiprotapi",
        "lib_AmfiProt_Amfitrack.cpp",
    ),
    os.path.join(
        amfitrack_dir,
        "lib",
        "amfiprotapi",
        "lib_AmfiProt_API.cpp",
    ),
    os.path.join(
        amfitrack_dir,
        "lib",
        "lib_crc",
        "lib_CRC.cpp",
    ),
    os.path.join(
        amfitrack_dir,
        "lib",
        "lib_generic_parameter",
        "lib_Generic_Parameter.cpp",
    ),
    os.path.join(
        amfitrack_dir,
        "lib",
        "lib_log",
        "lib_log.cpp",
    ),
    os.path.join(
        amfitrack_dir,
        "lib",
        "lib_time",
        "lib_time.cpp",
    ),
    os.path.join(
        amfitrack_dir,
        "drv",
        "drv_USB",
        "HID_Monitor.cpp",
    ),
]

for source_path in amfitrack_sources:
    if not os.path.isfile(source_path):
        print_error(
            "Missing AMFITRACK source file: {}".format(source_path)
        )
        sys.exit(1)

# ---------------------------------------------------------------------------
# HIDAPI platform backend
# ---------------------------------------------------------------------------

def find_first_existing(paths):
    for path in paths:
        if os.path.isfile(path):
            return path

    return None


hidapi_source = None

if env["platform"] == "windows":
    hidapi_source = find_first_existing(
        [
            os.path.join(
                hidapi_dir,
                "windows",
                "hid.c",
            ),
            os.path.join(
                hidapi_dir,
                "src",
                "windows",
                "hid.c",
            ),
        ]
    )

    env.AppendUnique(
        LIBS=[
            "setupapi",
            "cfgmgr32",
        ]
    )

    env.AppendUnique(
        CPPDEFINES=[
            "_CRT_SECURE_NO_WARNINGS",
        ]
    )

elif env["platform"] == "linux":
    hidapi_source = find_first_existing(
        [
            os.path.join(
                hidapi_dir,
                "linux",
                "hid.c",
            ),
            os.path.join(
                hidapi_dir,
                "src",
                "linux",
                "hid.c",
            ),
        ]
    )

    # Requires pkg-config and libudev development files in CI.
    env.ParseConfig(
        "pkg-config --cflags --libs libudev"
    )

elif env["platform"] == "macos":
    hidapi_source = find_first_existing(
        [
            os.path.join(
                hidapi_dir,
                "mac",
                "hid.c",
            ),
            os.path.join(
                hidapi_dir,
                "src",
                "mac",
                "hid.c",
            ),
        ]
    )

elif env["platform"] == "macos":
# Each "-framework X" must stay a single list item: AppendUnique
# de-duplicates identical items, which would strip the repeated
# "-framework" tokens from a paired list and produce a malformed
# link command ("no such file or directory: 'CoreFoundation'").
    env.AppendUnique(
        LINKFLAGS=[
            "-framework IOKit",
            "-framework CoreFoundation",
            "-framework AppKit",
        ]
    )

else:
    print_error(
        "AMFITRACK SCons integration is not configured "
        "for platform: {}".format(env["platform"])
    )
    sys.exit(1)

if hidapi_source is None:
    print_error(
        "Could not locate the HIDAPI backend for platform: "
        "{}".format(env["platform"])
    )
    sys.exit(1)

amfitrack_sources.append(hidapi_source)

# ---------------------------------------------------------------------------
# Compile project and third-party sources into build/, not the submodules
# ---------------------------------------------------------------------------

configuration_dir = "{}.{}.{}".format(
    env["platform"],
    env["target"],
    env.get("arch", "unknown"),
)

object_root = os.path.join(
    "build",
    "obj",
    configuration_dir,
)


def compile_shared_objects(source_paths, source_root, output_group):
    objects = []

    for source_entry in source_paths:
        source_path = str(source_entry)
        relative_source = os.path.relpath(
            source_path,
            source_root,
        )

        relative_without_extension = os.path.splitext(
            relative_source
        )[0]

        object_target = os.path.join(
            object_root,
            output_group,
            relative_without_extension,
        )

        objects += env.SharedObject(
            target=object_target,
            source=source_entry,
        )

    return objects


extension_objects = compile_shared_objects(
    extension_sources,
    "src",
    "extension",
)

amfitrack_objects = compile_shared_objects(
    amfitrack_sources,
    amfitrack_dir,
    "amfitrack",
)

sources = []
sources += extension_objects
sources += amfitrack_objects

print("GDExtension source files:")
for source_entry in extension_sources:
    print("  {}".format(source_entry))

print("AMFITRACK/HIDAPI source files:")
for source_entry in amfitrack_sources:
    print("  {}".format(source_entry))

print("Object output directory: {}".format(object_root))

# ---------------------------------------------------------------------------
# Documentation
# ---------------------------------------------------------------------------

if env["target"] in ["editor", "template_debug"]:
    try:
        doc_data = env.GodotCPPDocData(
            "src/gen/doc_data.gen.cpp",
            source=Glob("doc_classes/*.xml"),
        )

        # GodotCPPDocData may return one node or a list of nodes. Passing it
        # directly to SharedObject lets SCons manage the generated dependency.
        doc_object_target = os.path.join(
            object_root,
            "generated",
            "doc_data.gen",
        )

        sources += env.SharedObject(
            target=doc_object_target,
            source=doc_data,
        )
    except AttributeError:
        print(
            "Not including class reference because this "
            "godot-cpp version does not provide GodotCPPDocData."
        )

# ---------------------------------------------------------------------------
# Output filename
# ---------------------------------------------------------------------------

suffix = (
    env["suffix"]
    .replace(".dev", "")
    .replace(".universal", "")
)

lib_filename = "{}{}{}{}".format(
    env.subst("$SHLIBPREFIX"),
    libname,
    suffix,
    env.subst("$SHLIBSUFFIX"),
)

# ---------------------------------------------------------------------------
# Build and install the GDExtension
# ---------------------------------------------------------------------------

library = env.SharedLibrary(
    target=os.path.join(
        "bin",
        env["platform"],
        lib_filename,
    ),
    source=sources,
)

copy = env.Install(
    os.path.join(
        projectdir,
        "bin",
        env["platform"],
    ),
    library,
)

Default(library, copy)

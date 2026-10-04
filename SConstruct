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
    "lib",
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
# C++20
# ---------------------------------------------------------------------------

if env["platform"] == "windows" and env.get("use_mingw", False) is False:
    # MSVC
    env.AppendUnique(
        CXXFLAGS=[
            "/std:c++20",
            "/permissive-",
        ]
    )
else:
    # GCC, Clang, MinGW and Apple Clang
    env.AppendUnique(
        CXXFLAGS=[
            "-std=c++20",
        ]
    )

# ---------------------------------------------------------------------------
# Include directories
# ---------------------------------------------------------------------------

env.AppendUnique(
    CPPPATH=[
        "src",
        amfitrack_dir,
        os.path.join(amfitrack_dir, "src"),
        os.path.join(amfitrack_dir, "lib", "amfiprotapi"),
        os.path.join(amfitrack_dir, "lib", "lib_crc"),
        os.path.join(
            amfitrack_dir,
            "lib",
            "lib_generic_parameter",
        ),
        os.path.join(amfitrack_dir, "lib", "lib_macro"),
        os.path.join(amfitrack_dir, "lib", "lib_queue"),
        os.path.join(hidapi_dir, "hidapi"),
    ]
)

# ---------------------------------------------------------------------------
# GDExtension sources
# ---------------------------------------------------------------------------

sources = []

sources += Glob("src/*.cpp")
sources += Glob("src/Origin/*.cpp")

# ---------------------------------------------------------------------------
# AMFITRACK SDK sources
# ---------------------------------------------------------------------------

sources += [
    os.path.join(amfitrack_dir, "Amfitrack.cpp"),
    os.path.join(
        amfitrack_dir,
        "src",
        "AmfitrackNode.cpp",
    ),
    os.path.join(
        amfitrack_dir,
        "src",
        "usb_connection.cpp",
    ),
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
        "lib_CRC.c",
    ),
    os.path.join(
        amfitrack_dir,
        "lib",
        "lib_generic_parameter",
        "lib_Generic_Parameter.c",
    ),
    os.path.join(
        amfitrack_dir,
        "lib",
        "lib_queue",
        "lib_Queue.c",
    ),
]

# ---------------------------------------------------------------------------
# HIDAPI platform backend
# ---------------------------------------------------------------------------

def find_first_existing(paths):
    for path in paths:
        if os.path.isfile(path):
            return path

    return None


if env["platform"] == "windows":
    hidapi_source = find_first_existing(
        [
            os.path.join(hidapi_dir, "windows", "hid.c"),
            os.path.join(
                hidapi_dir,
                "src",
                "windows",
                "hid.c",
            ),
        ]
    )

    if hidapi_source is None:
        print_error(
            "Could not locate the HIDAPI Windows backend."
        )
        sys.exit(1)

    sources.append(hidapi_source)

    # HIDAPI's Windows backend uses Windows configuration and HID APIs.
    env.AppendUnique(
        LIBS=[
            "setupapi",
            "cfgmgr32",
        ]
    )

    # Suppress CRT deprecation warnings from third-party C code.
    env.AppendUnique(
        CPPDEFINES=[
            "_CRT_SECURE_NO_WARNINGS",
        ]
    )

elif env["platform"] == "linux":
    # Use the Linux hidraw backend. It requires libudev development headers.
    hidapi_source = find_first_existing(
        [
            os.path.join(hidapi_dir, "linux", "hid.c"),
            os.path.join(
                hidapi_dir,
                "src",
                "linux",
                "hid.c",
            ),
        ]
    )

    if hidapi_source is None:
        print_error(
            "Could not locate the HIDAPI Linux hidraw backend."
        )
        sys.exit(1)

    sources.append(hidapi_source)

    env.ParseConfig(
        "pkg-config --cflags --libs libudev"
    )

elif env["platform"] == "macos":
    hidapi_source = find_first_existing(
        [
            os.path.join(hidapi_dir, "mac", "hid.c"),
            os.path.join(
                hidapi_dir,
                "src",
                "mac",
                "hid.c",
            ),
        ]
    )

    if hidapi_source is None:
        print_error(
            "Could not locate the HIDAPI macOS backend."
        )
        sys.exit(1)

    sources.append(hidapi_source)

    env.AppendUnique(
        LINKFLAGS=[
            "-framework",
            "IOKit",
            "-framework",
            "CoreFoundation",
            "-framework",
            "AppKit",
        ]
    )

else:
    print_error(
        "AMFITRACK SCons integration is not configured "
        "for platform: {}".format(env["platform"])
    )
    sys.exit(1)

# ---------------------------------------------------------------------------
# Documentation
# ---------------------------------------------------------------------------

if env["target"] in ["editor", "template_debug"]:
    try:
        doc_data = env.GodotCPPDocData(
            "src/gen/doc_data.gen.cpp",
            source=Glob("doc_classes/*.xml"),
        )
        sources.append(doc_data)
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
# Build GDExtension
# ---------------------------------------------------------------------------

library = env.SharedLibrary(
    target="bin/{}/{}".format(
        env["platform"],
        lib_filename,
    ),
    source=sources,
)

copy = env.Install(
    "{}/bin/{}/".format(
        projectdir,
        env["platform"],
    ),
    library,
)

Default(library, copy)

# AmfiTrack Godot GDExtension

A native **Godot 4 GDExtension** wrapper for the **AmfiTrack C++ SDK**, providing seamless integration of AmfiTrack tracking and locomotion hardware into Godot projects.

This extension exposes the functionality of the AmfiTrack SDK through a Godot-friendly API, making it easy to use real-time tracking data in games, simulations, virtual reality experiences, and research applications.

## Features

- ✅ Native GDExtension implementation for Godot 4.x
- ✅ Direct integration with the AmfiTrack C++ SDK (current, non-deprecated API)
- ✅ Simple and intuitive Godot API
- ✅ Real-time movement and tracking data
- ✅ Tracking-state signals (`tracking_lost` / `tracking_recovered`)
- ✅ High-performance C++ backend with mutex-protected device snapshots
- ✅ Cross-platform: Windows and Linux
- ✅ Easy integration into existing Godot projects

## Requirements

### Software

- Godot 4.5 or newer
- SCons and Python 3 (primary build system)
- CMake 3.17 or newer (alternative build system)
- A C++17-compatible compiler (MSVC, GCC, or Clang)
- Git

### Supported Platforms

- Windows (x86_64, x86_32)
- Linux (x86_64; requires `libudev` development files)

macOS is not currently supported: the AMFITRACK SDK's HIDAPI backend builds, but the macOS toolchain chain (Apple libc++ `<format>` assert under C++20, CoreFoundation/IOKit framework linking) has proven unreliable. Contributions welcome.

## Dependencies

This project depends on the following libraries:

- **godot-cpp**
https://github.com/godotengine/godot-cpp

- **AmfiTrack C++ SDK**
https://github.com/amfitech/amfitrack_cpp_SDK

## Building

Initialize the submodules, then build with SCons:

```sh
git submodule update --init --recursive
scons platform=windows arch=x86_64 target=template_debug
```

Common variations:

```sh
# Linux (requires pkg-config and libudev-dev)
scons platform=linux arch=x86_64 target=template_release
```

The built library is written to `bin/<platform>/` and copied into `project/bin/<platform>/` so the bundled demo project picks it up automatically.

A CMake build is also available (`cmake -B build && cmake --build build`), but SCons is the primary and tested path.

> **Note:** the project builds as C++17, which is godot-cpp's default; nothing in the extension, the SDK, or godot-cpp requires C++20.

## Usage

1. Add an **AmfiTrackOrigin** node as the root (or parent) of your tracking setup. It owns the SDK session: the first origin to enter the tree initializes the SDK and starts its background thread; when the last origin leaves the tree (game stopped, scene changed), the thread is joined and USB handles are closed.
2. Add one **AmfiTrackNode** per tracked sensor as a **direct child** of the origin, and set its `device_id` (2–16).

Each `AmfiTrackNode` updates its transform every frame from the tracked device:

- The AmfiTrack frame is Z-up; Godot is Y-up. The extension remaps positions `(x, y, z) → (y, z, x)` and reorders the orientation quaternion to match.
- `movement_type` selects how the node reaches the target: `Teleport` (snap) or `MoveToward` (smooth motion at `move_speed` meters per second).
- `threshold` suppresses sub-centimeter jitter (in meters).

Useful properties and methods:

| Class | Member | Purpose |
|---|---|---|
| `AmfiTrackOrigin` | `world_scale` | Scale factor applied to tracked positions |
| `AmfiTrackOrigin` | `is_device_active(id)` | Whether a sensor with that ID is connected |
| `AmfiTrackNode` | `device_id` | Which sensor to track (2–16) |
| `AmfiTrackNode` | `movement_type`, `move_speed` | Locomotion smoothing |
| `AmfiTrackNode` | `threshold` | Position jitter suppression |
| `AmfiTrackNode` | `get_pose()`, `get_imu()`, `get_sensor()` | Snapshot data holders (`AmfitrackPose`, `AmfitrackImu`, `AmfitrackSensorMeasurement`) |
| `AmfiTrackNode` | signals `tracking_lost`, `tracking_recovered` | Emitted when the device's pose state crosses the tracking boundary |

Example (GDScript):

```gdscript
extends AmfiTrackNode

func _on_tracking_lost() -> void:
    print("AmfiTrack tracking lost for device ", get_id())

func _on_tracking_recovered() -> void:
    print("AmfiTrack tracking recovered")
```

## Purpose

The goal of this project is to bridge the gap between the native AmfiTrack SDK and the Godot Engine by providing:

- Godot-compatible classes and methods
- Simplified device initialization and management
- Access to tracking, movement, and locomotion data from GDScript and C#
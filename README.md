# AmfiTrack Godot GDExtension
 
A native **Godot 4 GDExtension** wrapper for the **AmfiTrack C++ SDK**, providing seamless integration of AmfiTrack tracking and locomotion hardware into Godot projects.
 
This extension exposes the functionality of the AmfiTrack SDK through a Godot-friendly API, making it easy to use real-time tracking data in games, simulations, virtual reality experiences, and research applications.
 
## Features
 
- ✅ Native GDExtension implementation for Godot 4.x
- ✅ Direct integration with the AmfiTrack C++ SDK
- ✅ Simple and intuitive Godot API
- ✅ Real-time movement and tracking data
- ✅ High-performance C++ backend
- ✅ Cross-platform architecture
- ✅ Easy integration into existing Godot projects
 
## Requirements
 
### Software
 
- Godot 4.2 or newer
- CMake 3.20 or newer
- C++17 compatible compiler
- Git
 
### Supported Platforms
 
- Windows
- Linux

### Linux USB permissions

The AmfiTrack Source and Hub use HID devices and are not normally readable by
a regular desktop user. Install the included udev rule before running Godot:

```bash
sudo cp 99-amfitrack.rules /etc/udev/rules.d/
sudo udevadm control --reload-rules
sudo udevadm trigger
```

Unplug and reconnect both devices after installing the rule. Re-login or
restart the Godot session if the devices were already connected.

 
## Dependencies
 
This project depends on the following libraries:
 
- **godot-cpp**
https://github.com/godotengine/godot-cpp
 
- **AmfiTrack C++ SDK**
https://github.com/amfitech/amfitrack_cpp_SDK
 
## Purpose
 
The goal of this project is to bridge the gap between the native AmfiTrack SDK and the Godot Engine by providing:
 
- Godot-compatible classes and methods
- Simplified device initialization and management
- Access to tracking, movement, and locomotion data from GDScript and C#

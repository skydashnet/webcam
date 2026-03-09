<p align="center">
  <img src="logo.png" width="128" height="128" alt="Webcam Apps Logo">
</p>

<h1 align="center">Webcam Apps</h1>

<p align="center">
  <b>Native C++/Qt6 Webcam Streaming Suite</b><br>
  Lightweight, Cross-Platform, Easy to Use
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C++-17-blue?logo=cplusplus" alt="C++17">
  <img src="https://img.shields.io/badge/Qt-6-green?logo=qt" alt="Qt6">
  <img src="https://img.shields.io/badge/Platform-Linux%20%7C%20Windows-orange" alt="Platform">
  <img src="https://img.shields.io/badge/License-MIT-yellow" alt="License">
</p>

---

## Overview

**Webcam Apps** is a lightweight, native webcam streaming suite built with **C++ and Qt6**. It consists of two standalone applications:

| App | Description |
|-----|-------------|
| **Webcam Receiver** (Client) | Receives video streams and feeds them to a virtual camera device (`/dev/video10` on Linux). Use it with Zoom, Google Meet, OBS, etc. |
| **Webcam Server** | Captures your local webcam and broadcasts the stream over the network via UDP, HTTP (MJPEG), or RTSP. |

Both apps run quietly in the **System Tray** with a clean, minimal UI.

## Features

- **Multiple Streaming Modes**: UDP Push, HTTP MJPEG Pull, RTSP Pull
- **Auto-Discovery (mDNS/SSDP)**: Server broadcasts its presence; Client finds it automatically with one click
- **Configurable Resolution & FPS**: 480p, 720p, 1080p at 15/30/60 FPS
- **Native Performance**: Pure C++ with Qt6, no Python/Node overhead
- **Persistent Settings**: Configuration saved via `QSettings` (native OS format)
- **Cross-Platform**: Designed for Linux (Arch, Debian, Ubuntu) and Windows

## Quick Start

### Download
Head over to the [Releases](../../releases) page and download the archive for your OS:
- `WebcamReceiver-Linux-x86_64.tar.gz`
- `WebcamServer-Linux-x86_64.tar.gz`

### Run on Linux
```bash
# Extract
tar -xzf WebcamReceiver-Linux-x86_64.tar.gz
cd WebcamReceiver-Linux

# Run
./WebcamReceiver
```

The app will appear as a camera icon in your system tray. Right-click to access settings and controls.

### Dependencies (Linux)
Make sure these are installed:

**Arch Linux:**
```bash
sudo pacman -S qt6-base gstreamer gst-plugins-base gst-plugins-good v4l2loopback-dkms
```

**Debian / Ubuntu:**
```bash
sudo apt install qt6-base-dev libqt6widgets6 gstreamer1.0-tools gstreamer1.0-plugins-base gstreamer1.0-plugins-good v4l2loopback-dkms
```

### Virtual Camera Setup (Linux)
The Receiver needs `v4l2loopback` to create a virtual webcam device:
```bash
sudo modprobe v4l2loopback devices=1 video_nr=10 card_label="LaptopCam" exclusive_caps=1
```

> **Tip:** You can allow passwordless loading by adding a sudoers rule:
> ```
> your_username ALL=(ALL) NOPASSWD: /usr/bin/modprobe v4l2loopback*, /usr/bin/rmmod v4l2loopback
> ```

## Usage

### Server (Broadcaster)
1. Launch **Webcam Server**
2. Right-click tray icon -> **Settings**
3. Choose broadcast mode:
   - **UDP Push**: Send directly to a client IP
   - **HTTP Server**: Open an MJPEG stream server
   - **RTSP Server**: Open an RTSP stream server
4. Set resolution, FPS, and enable mDNS discovery
5. Click **Start Broadcast**

### Client (Receiver)
1. Launch **Webcam Receiver**
2. Right-click tray icon -> **Settings**
3. Choose receive mode:
   - **UDP Listen**: Wait for incoming UDP stream
   - **HTTP Pull**: Pull MJPEG from a server URL
   - **RTSP Pull**: Pull RTSP from a server URL
4. Click **Auto-Discovery** to find servers on your network, or enter IP manually
5. Click **Start Receive**

The received video stream will be available as a virtual webcam device for use in any video conferencing app.

## Build from Source

### Requirements
- CMake 3.16+
- Qt6 (Core, Gui, Widgets, Network)
- GCC 11+ or MSVC 2019+
- GStreamer 1.x

### Build
```bash
# Clone
git clone https://github.com/skydashnet/webcam.git
cd webcam

# Build Client
cd client
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)

# Build Server
cd ../server
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
```

### Automated Release Build
```bash
# Linux release (creates .tar.gz packages)
./build_release_linux.sh

# Windows cross-compile (requires mingw-w64 toolchain)
./build_release_windows.sh
```

## Project Structure

```
webcam/
├── client/                  # Webcam Receiver (Client)
│   ├── CMakeLists.txt
│   ├── main.cpp
│   ├── sistem_tray.h/cpp    # System tray management
│   ├── jendela_pengaturan.h/cpp  # Settings dialog
│   ├── pengelola_streaming.h/cpp # GStreamer process controller
│   └── penemu_kamera.h/cpp  # mDNS camera discovery
├── server/                  # Webcam Server
│   ├── CMakeLists.txt
│   ├── main.cpp
│   ├── sistem_tray.h/cpp    # System tray management
│   ├── jendela_pengaturan.h/cpp  # Settings dialog
│   ├── pengelola_siaran.h/cpp    # GStreamer broadcaster
│   └── penyiar_kamera.h/cpp # mDNS/SSDP responder
├── build_release_linux.sh   # Automated Linux build script
├── build_release_windows.sh # Automated Windows cross-compile script
├── logo.png                 # Application logo
└── .gitignore
```

## License

MIT License. See [LICENSE](LICENSE) for details.

---

<p align="center">
  Made with ❤️ by <a href="https://github.com/skydashnet">skydashnet</a>
</p>

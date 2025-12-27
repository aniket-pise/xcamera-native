# XCamera

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![C++](https://img.shields.io/badge/C%2B%2B-20-blue)]()
[![Platform](https://img.shields.io/badge/Platform-Linux-lightgrey)]()

A lightweight C++ library that simplifies V4L2 camera operations for access and streaming on Linux. It provides device discovery, format conversion, and real-time streaming using zero-copy memory mapping for ultra-low latency performance.

> **Note:** This repository contains the core C++ backend used by the Flutter package **[`xcamera`](https://pub.dev/packages/xcamera)**.

## Table of Contents

- [Features](#features)
- [Architecture](#architecture)
- [V4L2 Formats Supported for ARGB Conversion](#v4l2-formats-supported-for-argb-conversion)
- [Dependencies](#dependencies)
- [Building and Installation](#building-and-installation)
- [Usage](#usage)
- [License](#license)
- [Contributing](#contributing)
  - [How to Contribute](#how-to-contribute)
  - [Contribution Guidelines](#contribution-guidelines)
  - [Reporting Issues](#reporting-issues)
- [Acknowledgments](#acknowledgments)

## Features

   - **Device Enumeration:** Discover and list available V4L2 camera devices.
   - **Format Conversion:** Convert 19 V4L2 pixel formats to ARGB.
   - **Zero-Copy Streaming:** Memory-mapped buffers for direct frame access.
   - **Cross-Language FFI:** C-compatible API for Python, Dart, Rust, Go, etc.
   - **Real-Time Performance:** Optimized for real-time streaming.
   - **Thread-Safe Design:** Safe concurrent access.
   - **Comprehensive Error Handling:** Informative errors for reliable operation.

## Architecture

```pgsql
XCamera Framework
├── Device Module      ────┐
│   ├── Discovery          │  Device enumeration & capability detection
│   └── Control            │  Device open/close and management
├── Format Module      ────┤
│   ├── Enumeration        │  Supported formats, resolutions, and frame intervals
│   └── Conversion         │  Pixel format transformation to ARGB
└── Stream Module      ────┘
    └── Control            │  Manage video streaming: start, stop, and capture frames with buffering
```

## V4L2 Formats Supported for ARGB Conversion

XCamera supports conversion from 19 V4L2 pixel formats to ARGB, ensuring consistent and efficient frame access across various applications.

| **Format**      | **FourCC Code** |          **Status**          |
|:----------------|:---------------:|:----------------------------:|
| **YUYV**        |     `YUYV`      |       &#x2705; Tested        |
| **MJPEG**       |     `MJPG`      |       &#x2705; Tested        |
| **GREY**        |     `GREY`      |       &#x2705; Tested        |
| **UYVY**        |     `UYVY`      | &#x26a0;&#xfe0f; Implemented |
| **NV12**        |     `NV12`      | &#x26a0;&#xfe0f; Implemented |
| **NV21**        |     `NV21`      | &#x26a0;&#xfe0f; Implemented |
| **YUV420**      |     `YU12`      | &#x26a0;&#xfe0f; Implemented |
| **YUV422P**     |     `422P`      | &#x26a0;&#xfe0f; Implemented |
| **RGB24**       |     `RGB3`      | &#x26a0;&#xfe0f; Implemented |
| **RGB32**       |     `RGB4`      | &#x26a0;&#xfe0f; Implemented |
| **RGB565**      |     `RGBP`      | &#x26a0;&#xfe0f; Implemented |
| **BGR24**       |     `BGR3`      | &#x26a0;&#xfe0f; Implemented |
| **BGR32**       |     `BGR4`      | &#x26a0;&#xfe0f; Implemented |
| **BGR48**       |     `BGR6`      | &#x26a0;&#xfe0f; Implemented |
| **BGRA32**      |     `RA24`      | &#x26a0;&#xfe0f; Implemented |
| **ARGB32**      |     `BA24`      | &#x26a0;&#xfe0f; Implemented |
| **ARGB2101010** |     `AR30`      | &#x26a0;&#xfe0f; Implemented |
| **AYUV32**      |     `AYUV`      | &#x26a0;&#xfe0f; Implemented |
| **MM21**        |     `MM21`      | &#x26a0;&#xfe0f; Implemented |

|      Symbol      | Meaning                 | Description                                       |
|:----------------:|:------------------------|:--------------------------------------------------|
|     &#x2705;     | **Tested and Verified** | Fully validated on real hardware                  |
| &#x26a0;&#xfe0f; | **Implemented**         | Supported but not yet fully tested across devices |

## Dependencies

```bash
# Debian/Ubuntu
sudo apt install build-essential cmake pkg-config libv4l-dev libudev-dev libyuv-dev

# Fedora/RHEL/CentOS
sudo dnf install gcc-c++ cmake pkgconfig libv4l-devel systemd-devel libyuv-devel

# Arch Linux/Manjaro
sudo pacman -S base-devel cmake pkg-config v4l-utils systemd-libs libyuv

# OpenSUSE
sudo zypper install gcc-c++ cmake pkg-config libv4l-devel systemd-devel libyuv-devel
```

## Building and Installation

```bash
# Clone the repository from GitHub and navigate into the project directory
git clone https://github.com/aniket-pise/xcamera-native.git && cd xcamera-native

# Create a build directory and enter it
mkdir build && cd build

# Configure the project using CMake, and then build it using make
cmake .. && make

# Install the library and headers system-wide (Optional)
sudo make install
```

**Requires:**

   - Linux with Kernel 4.4+
   - C++20 compatible compiler (e.g., GCC 10+ or Clang 10+)
   - CMake 3.20+
   - `libudev`, `libyuv`, and `libv4l` development packages

## Usage

Integrate XCamera into C++ applications or access it from other languages via its C-compatible API to enumerate devices, initialize streams, and capture frames.

   1. **For C++ Developers**
   
      Follow the steps below to integrate **XCamera** into a C++ application using CMake.
   
      - **Example `CMakeLists.txt`**
      
         Create a new directory (e.g. `camera_app`), add a `CMakeLists.txt` file, and use the following configuration to link your application with XCamera.

         ```cmake
         cmake_minimum_required(VERSION 3.20)
         project(CameraApp)
         
         set(CMAKE_CXX_STANDARD 20)
         
         # Add the path to the installed xcamera library and headers
         include_directories(/usr/local/include/xcamera)
         
         # Link against the xcamera library
         link_directories(/usr/local/lib64)
         
         # Add your application's source file
         add_executable(camera_app main.cpp)
         
         # Link your application against xcamera
         target_link_libraries(camera_app PRIVATE xcamera)
         ```
   
         > **Note:** Make sure XCamera is installed system-wide (`sudo make install`) before configuring your application.
   
      - **Example `main.cpp`**
   
         Create a `main.cpp` file in the same directory as `CMakeLists.txt` with the following implementation.
         
         ```c++
         #include <chrono>
         #include <iostream>
         
         #include <xcamera/xcamera.hpp>
         
         int main(int argc, char *argv[]) {
           // Array to store discovered video devices and device count
           XCamera::Device::Struct::Device *devices = nullptr;
           int device_count = 0;
         
           // Discover all available V4L2 video devices on the system
           auto enumerate_devices_status = XCamera::Device::Enumerator::enumerateDevices(&devices, &device_count);
           if (enumerate_devices_status != XCamera::Device::Enumerator::Status::Success || device_count == 0) {
             return 0;
           }
         
           // Open the first available video device for operations
           int fd = XCamera::Device::Controller::open(devices[0].node);
           if (fd < 0) {
             XCamera::Device::Enumerator::releaseDevices(&devices, device_count);
             return 0;
           }
         
           // Structure to query and store device capabilities
           v4l2_capability capabilities{};
         
           // Query device capabilities to determine supported features
           auto capabilities_status = XCamera::Device::Controller::getCapabilities(fd, &capabilities);
           if (capabilities_status != XCamera::Device::Controller::Status::Success) {
             XCamera::Device::Enumerator::releaseDevices(&devices, device_count);
             XCamera::Device::Controller::close(fd);
             return 0;
           }
         
           // Verify device supports both video capture and streaming I/O
           if (!(capabilities.capabilities & V4L2_CAP_VIDEO_CAPTURE && capabilities.capabilities & V4L2_CAP_STREAMING)) {
             XCamera::Device::Enumerator::releaseDevices(&devices, device_count);
             XCamera::Device::Controller::close(fd);
             return 0;
           }
         
           // Array to store supported pixel format descriptors
           v4l2_fmtdesc *format_descriptors = nullptr;
           int format_count = 0;
         
           // Enumerate all pixel formats supported by the device (e.g., YUYV, MJPEG, H264)
           auto enumerate_format_descriptors_status = XCamera::Format::Enumerator::enumerateFormatDescriptors(
             fd,
             capabilities.capabilities,
             &format_descriptors,
             &format_count
           );
           if (enumerate_format_descriptors_status != XCamera::Format::Enumerator::Status::Success || format_count == 0) {
             XCamera::Device::Enumerator::releaseDevices(&devices, device_count);
             XCamera::Device::Controller::close(fd);
             return 0;
           }
         
           // Array to store supported frame sizes for the selected pixel format
           v4l2_frmsizeenum *frame_sizes = nullptr;
           int sizes_count = 0;
         
           // Enumerate supported resolutions for the first available pixel format
           auto enumerate_frame_sizes_status = XCamera::Format::Enumerator::enumerateFrameSizes(
             fd,
             format_descriptors[0].pixelformat,
             &frame_sizes,
             &sizes_count
           );
           if (enumerate_frame_sizes_status != XCamera::Format::Enumerator::Status::Success || sizes_count == 0) {
             XCamera::Format::Enumerator::releaseFormatDescriptors(format_descriptors);
             XCamera::Device::Enumerator::releaseDevices(&devices, device_count);
             XCamera::Device::Controller::close(fd);
             return 0;
           }
         
           // Array to store supported frame intervals (frame rates) for selected resolution
           v4l2_frmivalenum *frame_intervals = nullptr;
           int intervals_count = 0;
         
           // Enumerate supported frame rates for the selected format and resolution
           auto enumerate_frame_intervals_status = XCamera::Format::Enumerator::enumerateFrameIntervals(
             fd,
             frame_sizes[0].pixel_format,
             frame_sizes[0].discrete.width,
             frame_sizes[0].discrete.height,
             &frame_intervals,
             &intervals_count
           );
           if (enumerate_frame_intervals_status != XCamera::Format::Enumerator::Status::Success || intervals_count == 0) {
             XCamera::Format::Enumerator::releaseFrameSizes(frame_sizes);
             XCamera::Format::Enumerator::releaseFormatDescriptors(format_descriptors);
             XCamera::Device::Enumerator::releaseDevices(&devices, device_count);
             XCamera::Device::Controller::close(fd);
             return 0;
           }
         
           // Initialize streaming state and frame buffer structures
           XCamera::Stream::Struct::State state{};
           XCamera::Stream::Struct::XCameraFrame frame{};
         
           // Configure stream parameters using discovered format, resolution, and buffer count
           state = {
             .buffer_count = 4,
             .format = {
               .width = frame_intervals[0].width,
               .height = frame_intervals[0].height,
               .pixelformat = frame_intervals[0].pixel_format,
             },
           };
         
           // Initialize video stream with configured parameters and allocate buffers
           auto stream_init_status = XCamera::Stream::Controller::init(fd, &frame, &state);
           if (stream_init_status != XCamera::Stream::Controller::Status::Success) {
             XCamera::Format::Enumerator::releaseFrameIntervals(frame_intervals);
             XCamera::Format::Enumerator::releaseFrameSizes(frame_sizes);
             XCamera::Format::Enumerator::releaseFormatDescriptors(format_descriptors);
             XCamera::Device::Enumerator::releaseDevices(&devices, device_count);
             XCamera::Device::Controller::close(fd);
             return 0;
           }
         
           // Start the video stream to begin frame capture
           auto stream_start_status = XCamera::Stream::Controller::startStream(fd, &state);
           if (stream_start_status != XCamera::Stream::Controller::Status::Success) {
             XCamera::Stream::Controller::dispose(&frame, &state);
             XCamera::Format::Enumerator::releaseFrameIntervals(frame_intervals);
             XCamera::Format::Enumerator::releaseFrameSizes(frame_sizes);
             XCamera::Format::Enumerator::releaseFormatDescriptors(format_descriptors);
             XCamera::Device::Enumerator::releaseDevices(&devices, device_count);
             XCamera::Device::Controller::close(fd);
             return 0;
           }
         
           // Set up 5-second capture duration and calculate frame timeout
           constexpr int capture_duration_sec = 5;
           const auto start_time = std::chrono::steady_clock::now();
           
           // Calculate timeout based on frame interval
           int timeout_ms = (frame_intervals[0].discrete.numerator / frame_intervals[0].discrete.denominator) * 1000;
         
           // Counters:
           // index 0 -> Success
           // index 1 -> NoFrameAvailable
           // index 2 -> Failure / Other errors
           int frame_stats[3] = {0, 0, 0};
      
           // Main capture loop: capture frames for specified duration
           while (std::chrono::steady_clock::now() - start_time < std::chrono::seconds(capture_duration_sec)) {
             auto stream_capture_status = XCamera::Stream::Controller::captureFrame(
               fd,
               &frame,
               &state,
               timeout_ms
             );
             switch (stream_capture_status) {
               case XCamera::Stream::Controller::Status::Success:
                 frame_stats[0]++;
                 break;
               case XCamera::Stream::Controller::Status::NoFrameAvailable:
                 frame_stats[1]++;
                 break;
               default:
                 frame_stats[2]++;
                 break;
             }
           }
           
           // Print capture statistics after streaming ends
           std::cout << "Capture Summary:" << std::endl;
           std::cout << "  Frames Captured     : " << frame_stats[0] << std::endl;
           std::cout << "  No Frame Available  : " << frame_stats[1] << std::endl;
           std::cout << "  Capture Failures    : " << frame_stats[2] << std::endl;
         
           // Stop the video stream to end frame capture
           XCamera::Stream::Controller::stopStream(fd, &state);
         
           // Release all streaming resources (unmap buffers, free memory)
           XCamera::Stream::Controller::dispose(&frame, &state);
         
           // Release format enumeration resources
           XCamera::Format::Enumerator::releaseFrameIntervals(frame_intervals);
         
           // Release frame size enumeration resources
           XCamera::Format::Enumerator::releaseFrameSizes(frame_sizes);
         
           // Release format descriptor resources
           XCamera::Format::Enumerator::releaseFormatDescriptors(format_descriptors);
         
           // Release device enumeration resources
           XCamera::Device::Enumerator::releaseDevices(&devices, device_count);
         
           // Close the device file descriptor
           XCamera::Device::Controller::close(fd);
         }
         ```
      
      - **Build and Run Example**
   
         In the application directory (e.g. `camera_app`), run the following commands to configure, compile, and execute the example:
      
         ```bash
         # Create a build directory and enter it
         mkdir build && cd build
         
         # Configure and build the project
         cmake .. && make
         
         # Run the application
         ./camera_app
         ```

   2. **For Other Languages (via FFI)**
   
      XCamera provides a C-compatible API for use from languages like Python, Dart, Rust, or Go, with the example below showing usage in Python.

      - **Flutter Integration**

         This repository contains the core C++ backend for the Flutter package **[`xcamera`](https://pub.dev/packages/xcamera)**, exposed to Flutter through Dart FFI.

         **Related Repositories**

           - **Flutter Package (pub.dev):**  
             https://pub.dev/packages/xcamera
           
           - **Flutter Package Source (GitHub):**  
             https://github.com/aniket-pise/xcamera

         > **Note:** If you are building a Flutter application, use the Flutter package rather than linking against this library directly.
   
      - **Example: Python (`ctypes`)**

         Create a `main.py` file and use Python's `ctypes` to load `libxcamera.so` with the following example.

         ```python
         import ctypes
         import json
         
         # Define a structure that matches the C++ Device struct
         class XCameraDevice(ctypes.Structure):
           """
           This class represents a camera device structure, 
           mirroring the C++ Device struct.
         
           Fields:
             - index: An integer representing the device index.
             - node: A string representing the device node.
             - isInitialized: A boolean flag indicating whether the device is initialized.
           """
           _fields_ = [
             ("index", ctypes.c_int),
             ("node", ctypes.c_char_p),
             ("isInitialized", ctypes.c_bool),
           ]

         try:
           # Load the installed shared library
           libxcamera = ctypes.CDLL("/usr/local/lib64/libxcamera.so")

           # Define the function signatures from the FFI
           enumerate_devices = libxcamera.xcamera_device_enumerator_enumerate_devices
           enumerate_devices.argtypes = [ctypes.POINTER(ctypes.POINTER(XCameraDevice)), ctypes.POINTER(ctypes.c_int)]
           enumerate_devices.restype = ctypes.c_int

           # Function to release the devices once enumeration is done
           release_devices = libxcamera.xcamera_device_enumerator_release_devices
           release_devices.argtypes = [ctypes.POINTER(ctypes.POINTER(XCameraDevice)), ctypes.c_int]

           # Call the FFI function to enumerate devices
           devices_ptr = ctypes.POINTER(XCameraDevice)()
           count = ctypes.c_int(0)

           # Enumerate the devices, result will be 0 if successful
           result = enumerate_devices(ctypes.byref(devices_ptr), ctypes.byref(count))

           # Check if devices were found and enumerated successfully
           if result == 0 and count.value > 0:
             # Prepare a list to hold the device info dictionaries
             devices_list = []

             # Iterate through the devices and collect each one's data
             for i in range(count.value):
               # Get each device from the enumerated list
               device = devices_ptr[i]

               # Create a dictionary for the camera
               device_info = {
                 "index": device.index,
                 "node": device.node.decode('utf-8'),  # Decode the node to a UTF-8 string
                 "isInitialized": "Yes" if device.isInitialized else "No"
               }

               # Add the device info to the list
               devices_list.append(device_info)

             # Convert the list to a JSON string and print it for display
             print(json.dumps(devices_list, indent=2))

             # Clean up memory after device enumeration is complete
             release_devices(ctypes.byref(devices_ptr), count)
           else:
             # If no devices are found, display a message
             print("No cameras found.")
         except OSError:
           # Handle error if the shared library is not found
           print("Error: libxcamera.so not found. Make sure it is installed correctly.")
         except AttributeError:
           # Handle error if one or more functions are not found in the library
           print("Error: One or more functions not found in libxcamera.so.")
         ```

      - **Run Example**

         From the same directory, execute the following command:

         ```bash
         python3 main.py
         ```

## License

XCamera is licensed under the MIT License.

You are free to use, modify, and distribute this software for both commercial and non-commercial purposes, provided that the original copyright notice and permission notice are included in all copies or substantial portions of the software.

See the [LICENSE](LICENSE) file for the full license text.

## Contributing

Contributions are welcome! Whether it’s reporting bugs, improving documentation, or adding new features — your help is appreciated.

### How to Contribute

   1. **Fork** the repository on GitHub
   2. **Create** a new branch for your feature or fix
   
      ```bash
      git checkout -b feature/your-feature-name
      ```
   
   3. **Commit** your changes with clear messages
   
      ```bash
      git commit -m "Add feature: improve format conversion"
      ```
   
   4. **Push** to your fork and open a **Pull Request**

### Contribution Guidelines

   - Follow the project’s style guidelines
   - Ensure the project builds successfully and all tests pass
   - Update documentation where applicable

### Reporting Issues

If you find a bug or have a suggestion, please open an [issue](https://github.com/aniket-pise/xcamera-native/issues) on GitHub and include:

   - A clear description of the issue
   - Steps to reproduce (if applicable)
   - Expected vs actual behavior

## Acknowledgments

This project is built using several excellent open-source tools and technologies. Special thanks to the developers and maintainers of the following libraries:

   - **Video4Linux2** for providing a robust and reliable camera interface on Linux systems.
   - **libudev** for handling device detection and management across Linux-based platforms.
   - **libyuv** for enabling efficient image format conversions and video scaling.

Thanks to the open-source community for their contributions and inspiration, which made this project possible.

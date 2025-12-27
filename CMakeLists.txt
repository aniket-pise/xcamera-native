# Minimum CMake version required for this project
cmake_minimum_required(VERSION 3.20)

# Project name and programming language
set(PROJECT_NAME "xcamera")
project(${PROJECT_NAME} LANGUAGES CXX)

# C++ standard configuration
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required build tools and packages
find_package(PkgConfig REQUIRED)

# Detect udev - required for camera device management
pkg_check_modules(UDEV libudev)
if(NOT UDEV_FOUND)
  message(FATAL_ERROR
    "libudev not found. Please install it using your package manager:\n"
    "  - Ubuntu/Debian : sudo apt install libudev-dev\n"
    "  - Fedora        : sudo dnf install systemd-devel\n"
    "  - Arch Linux    : sudo pacman -S systemd\n"
    "Or search for 'libudev' using your package manager."
  )
endif()

# Detect libyuv — used for hardware-accelerated pixel format conversions
pkg_check_modules(YUV libyuv)
if(NOT YUV_FOUND)
  # Stop the build and tell the user how to install libyuv
  message(FATAL_ERROR
    "libyuv not found. Please install it using your package manager:\n"
    "  - Ubuntu/Debian : sudo apt install libyuv-dev\n"
    "  - Fedora        : sudo dnf install libyuv-devel\n"
    "  - Arch Linux    : sudo pacman -S libyuv\n"
    "\nAlternatively, build it manually from source:\n"
    "  git clone https://chromium.googlesource.com/libyuv/libyuv.git\n"
    "  cd libyuv && cmake . && make && sudo make install\n"
  )
endif()

# Create the main shared library target
add_library(${PROJECT_NAME} SHARED
  # Core source files
  src/core/device/controller.cpp
  src/core/device/enumerator.cpp
  src/core/format/controller.cpp
  src/core/format/enumerator.cpp
  src/core/stream/controller.cpp

  # Foreign Function Interface (FFI) implementations
  src/ffi/device/controller.cpp
  src/ffi/device/enumerator.cpp
  src/ffi/format/enumerator.cpp
  src/ffi/stream/controller.cpp
)

# Public include directories - exposed to library users
target_include_directories(${PROJECT_NAME} PUBLIC
  ${PROJECT_SOURCE_DIR}/include  # Project's public headers
  ${UDEV_INCLUDE_DIRS}           # udev development headers
  ${YUV_INCLUDE_DIRS}            # libyuv development headers
)

# Library dependencies
target_link_libraries(${PROJECT_NAME} PRIVATE
  ${UDEV_LIBRARIES}  # udev system library
  ${YUV_LIBRARIES}   # libyuv video processing library
)

# --- Installation Rules ---

# Specify installation directories for the project
include(GNUInstallDirs)

# Install the shared library target
install(TARGETS ${PROJECT_NAME}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

# Install the public header files from the 'include' directory
install(DIRECTORY include/
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

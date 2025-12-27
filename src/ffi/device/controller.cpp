// File Path: xcamera/src/ffi/device/controller.cpp

#include "xcamera/xcamera.hpp"

/**
 * @brief Foreign Function Interface (FFI) implementation for Camera Device Controller
 *
 * Provides C-compatible wrappers for the C++ Controller class methods
 * to enable interoperability with other languages through FFI.
 */
extern "C" {
  /**
   * @brief Opens a V4L2 device node
   *
   * @param device_node Path to device node (e.g. "/dev/video0")
   * @return File descriptor on success, -1 on failure (check errno)
   */
  int xcamera_device_controller_open(const char* device_node) {
    return XCamera::Device::Controller::open(device_node);
  }

  /**
   * @brief Closes an open V4L2 device file descriptor
   *
   * @param file_descriptor Valid file descriptor from open()
   * @return 0 on success, -1 on error (check errno)
   */
  int xcamera_device_controller_close(const int file_descriptor) {
    return XCamera::Device::Controller::close(file_descriptor);
  }

  /**
   * @brief Queries device capabilities
   *
   * @param file_descriptor Valid open file descriptor
   * @param capability Pointer to v4l2_capability struct to populate
   * @return 0 (Success) on success, non-zero error code on failure
   *
   * @note The capability structure will be zero-initialized before filling
   */
  int xcamera_device_controller_get_capabilities(
      const int file_descriptor,
      v4l2_capability* capability
  ) {
    return static_cast<int>(
      XCamera::Device::Controller::getCapabilities(
        file_descriptor,
        capability
      )
    );
  }
} // extern "C"

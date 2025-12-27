// File Path: xcamera/src/core/device/controller.cpp

#include "xcamera/xcamera.hpp"

namespace XCamera::Device {
  /**
   * @brief Opens a V4L2 video device node with read/write permissions.
   *
   * @param device_node Path to the V4L2 device (e.g. "/dev/video0")
   * @return File descriptor on success, -1 on failure (check errno for details)
   *
   * @note The device is opened in non-blocking mode by default.
   * @see man 2 open
   */
  int Controller::open(const char* device_node) { return ::open(device_node, O_RDWR); }

  /**
   * @brief Closes an open file descriptor for a V4L2 device.
   *
   * @param file_descriptor Valid file descriptor obtained from open()
   * @return 0 on success, -1 on error (check errno for details)
   *
   * @note After calling this, the file descriptor should not be used.
   * @see man 2 close
   */
  int Controller::close(const int file_descriptor) { return ::close(file_descriptor); }

  /**
   * @brief Queries and retrieves the capabilities of a V4L2 device.
   *
   * @param file_descriptor Valid file descriptor of an open V4L2 device
   * @param capability Pointer to v4l2_capability structure to be filled
   * @return Status::Success on success, error code on failure
   *
   * @details This function:
   * 1. Validates input parameters
   * 2. Clears the capability structure
   * 3. Performs VIDIOC_QUERYCAP ioctl
   * 4. Returns appropriate status
   *
   * @note Requires the device to be successfully opened first.
   * @see VIDIOC_QUERYCAP in videodev2.h
   */
  Controller::Status Controller::getCapabilities(const int file_descriptor, v4l2_capability* capability) {
    // Validate input parameters
    if (file_descriptor < 0 || capability == nullptr) {
      return Status::InvalidArguments;
    }

    // Initialize capability structure to zeros
    std::memset(capability, 0, sizeof(v4l2_capability));

    // Execute V4L2 capability query
    if (ioctl(file_descriptor, VIDIOC_QUERYCAP, capability) < 0) {
      return Status::QueryCapabilityFailed;
    }

    return Status::Success;
  }
} // namespace XCamera::Device

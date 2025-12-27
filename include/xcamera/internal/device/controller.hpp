// File Path: xcamera/include/xcamera/internal/device/controller.hpp

#pragma once

#ifndef XCAMERA_DEVICE_CONTROLLER_HPP
#define XCAMERA_DEVICE_CONTROLLER_HPP

namespace XCamera::Device {
  /**
   * @brief Controller class for managing V4L2 device operations.
   *
   * Provides static methods for basic device control operations.
   * All methods are thread-safe and can be called from multiple threads.
   */
  class Controller {
    public:
      /**
       * @brief Enumeration of possible operation status codes.
       *
       * These status codes are returned by Controller methods to indicate
       * success or specific failure conditions. Values are designed to be
       * compatible with both C++ and Dart via FFI.
       */
      enum class Status {
        Success                = 0x000000, ///< Operation completed successfully
        InvalidArguments       = 0x000001, ///< Invalid parameters were provided
        QueryCapabilityFailed  = 0x000002, ///< Failed to query device capabilities
      };

      /**
       * @brief Opens a V4L2 device node.
       *
       * @param device_node Path to the device node (e.g., "/dev/video0")
       * @return File descriptor on success, -1 on failure with errno set
       *
       * @note The caller is responsible for closing the file descriptor.
       */
      static int open(const char* device_node);

      /**
       * @brief Closes a previously opened device file descriptor.
       *
       * @param file_descriptor The file descriptor to close
       * @return 0 on success, -1 on failure with errno set
       */
      static int close(int file_descriptor);

      /**
       * @brief Queries device capabilities using V4L2 ioctl.
       *
       * @param file_descriptor Valid file descriptor for an open device
       * @param capability Pointer to v4l2_capability struct to fill
       * @return Status::Success on success, appropriate error code on failure
       *
       * @note This performs the VIDIOC_QUERYCAP ioctl call internally.
       * The capability structure will be zeroed before filling.
       */
      static Status getCapabilities(int file_descriptor, v4l2_capability* capability);
  };
} // namespace XCamera::Device

#endif // XCAMERA_DEVICE_CONTROLLER_HPP
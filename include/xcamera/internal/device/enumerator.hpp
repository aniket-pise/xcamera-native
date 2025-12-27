// File Path: xcamera/include/xcamera/internal/device/enumerator.hpp

#pragma once

#ifndef XCAMERA_DEVICE_ENUMERATOR_HPP
#define XCAMERA_DEVICE_ENUMERATOR_HPP

#include "xcamera/internal/device/struct/device.hpp"

namespace XCamera::Device {
  /**
   * @brief Provides functionality for enumerating video devices in the system
   *
   * This class handles the discovery and management of available V4L2-compatible
   * video devices. It provides methods to enumerate devices and clean up resources.
   */
  class Enumerator {
    public:
      /**
       * @brief Status codes for device enumeration operations
       *
       * These values are bitmask-compatible to allow combining error conditions.
       * All values are compatible with both C++ and Dart FFI.
       */
      enum class Status {
        Success                 = 0x000000, ///< Operation completed successfully
        InvalidArguments        = 0x000001, ///< Null pointer or invalid parameters provided
        UdevInitFailed          = 0x000002, ///< Failed to initialize udev context
        MemoryAllocationFailed  = 0x000003, ///< Failed to allocate required memory
      };

      /**
       * @brief Enumerates available video devices in the system
       *
       * @param[out] devices Pointer to array of Device pointers to be populated
       * @param[out] count Pointer to store the number of devices found
       * @return Status code indicating success or failure reason
       *
       * @note The caller is responsible for calling releaseDevices() to free
       *       allocated resources. The output array is allocated internally and
       *       must be released even if enumeration fails.
       */
      static Status enumerateDevices(Struct::Device** devices, int* count);

      /**
       * @brief Releases resources allocated by enumerateDevices()
       *
       * @param[in] devices Pointer to array of Device pointers to release
       * @param[in] count Number of devices in the array
       *
       * @note Safe to call with null pointers or zero count. After calling this,
       *       the devices pointer should not be used.
       */
      static void releaseDevices(Struct::Device** devices, int count);
  };
} // namespace XCamera::Device

#endif // XCAMERA_DEVICE_ENUMERATOR_HPP
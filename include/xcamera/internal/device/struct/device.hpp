// File Path: xcamera/include/xcamera/internal/device/struct/device.hpp

#pragma once

#ifndef XCAMERA_DEVICE_STRUCT_DEVICE_HPP
#define XCAMERA_DEVICE_STRUCT_DEVICE_HPP

namespace XCamera::Device::Struct {
  /**
   * @brief Represents information about a detected video device
   *
   * This structure holds basic identification and status information
   * for a V4L2-compatible video device detected in the system.
   * Used for device enumeration and management.
   */
  struct Device {
    /**
     * @brief System-assigned device index
     *
     * Corresponds to the number in device node path (e.g., 0 for "/dev/video0")
     * Used for consistent device identification across sessions.
     */
    int index;

    /**
     * @brief Path to the device node (e.g., "/dev/video0")
     *
     * Points to a null-terminated string containing the full path
     * to the device's character special file.
     *
     * @note The memory for this string is managed externally.
     * The pointer should remain valid while this structure is in use.
     */
    const char* node;

    /**
     * @brief Device initialization status flag
     *
     * Indicates whether the device has been successfully
     * initialized and is ready for operations.
     *
     * true = Device is initialized and available
     * false = Device exists but not initialized
     */
    bool isInitialized;
  };
} // namespace XCamera::Device::Struct

#endif // XCAMERA_DEVICE_STRUCT_DEVICE_HPP
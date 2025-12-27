// File Path: xcamera/src/core/device/enumerator.hpp

#include "xcamera/xcamera.hpp"

namespace XCamera::Device {
  /**
   * @brief Enumerates available video devices on the system using udev
   *
   * @param devices Double pointer to array of Device structures to be populated
   * @param count Pointer to store the number of devices found
   * @return Status::Success if enumeration completed,
   *         Status::InvalidArguments if null pointers are provided,
   *         Status::MemoryAllocationFailed if memory allocation fails
   *
   * @note The caller is responsible for freeing allocated memory using releaseDevices()
   */
  Enumerator::Status Enumerator::enumerateDevices(Struct::Device** devices, int* count) {
    // Validate input parameters
    if (!devices || !count) return Status::InvalidArguments;

    // Initialize udev context
    udev* udev = udev_new();

    // Check if udev context was created successfully
    if (!udev) return Status::UdevInitFailed;

    // Create enumeration for video4linux devices
    udev_enumerate* enumerate = udev_enumerate_new(udev);
    udev_enumerate_add_match_subsystem(enumerate, "video4linux");
    udev_enumerate_scan_devices(enumerate);

    // Get first device in enumeration list
    udev_list_entry* list_entry = nullptr;
    udev_list_entry* first_entry = udev_enumerate_get_list_entry(enumerate);

    // Tracks number of valid devices found
    int index = 0;

    // Iterate through all video devices
    udev_list_entry_foreach(list_entry, first_entry) {
      // Get syspath for current device entry
      const char* syspath = udev_list_entry_get_name(list_entry);

      // Create udev device from syspath
      udev_device* device = udev_device_new_from_syspath(udev, syspath);

      // Extract device information
      const char* device_node = udev_device_get_devnode(device);
      const char* device_index = udev_device_get_sysnum(device);
      const int isInitialized = udev_device_get_is_initialized(device);

      // Only process fully initialized devices with valid nodes
      if (device_node && device_index && isInitialized) {
        // Expand devices array to accommodate new device
        void* temp_devices = realloc(*devices, sizeof(Struct::Device) * (index + 1));

        // Check if memory allocation succeeded
        if (!temp_devices) {
          // Cleanup on allocation failure
          releaseDevices(devices, index);

          // Clean up udev resources before error return
          udev_device_unref(device);
          udev_enumerate_unref(enumerate);
          udev_unref(udev);

          // Failed to allocate memory for device data
          return Status::MemoryAllocationFailed;
        }

        // Update devices pointer with new allocation
        *devices = static_cast<Struct::Device*>(temp_devices);

        // Duplicate device node path string
        (*devices)[index].node = strdup(device_node);

        // Check if string duplication succeeded
        if (!(*devices)[index].node) {
          // Cleanup on string duplication failure
          releaseDevices(devices, index + 1);

          // Clean up udev resources before error return
          udev_device_unref(device);
          udev_enumerate_unref(enumerate);
          udev_unref(udev);

          // Failed to allocate memory for device data
          return Status::MemoryAllocationFailed;
        }

        // Parse and validate device index
        char* endptr = nullptr;
        const long parsed_index = strtol(device_index, &endptr, 10);

        // Check for valid integer conversion
        if (endptr == device_index || *endptr != '\0' || parsed_index < 0 || parsed_index > INT_MAX) {
          // Cleanup on invalid integer conversion
          releaseDevices(devices, index + 1);

          // Clean up udev resources before error return
          udev_device_unref(device);
          udev_enumerate_unref(enumerate);
          udev_unref(udev);

          // Failed to allocate memory for device data
          return Status::MemoryAllocationFailed;
        }

        // Store device information
        (*devices)[index].index = static_cast<int>(parsed_index);
        (*devices)[index].isInitialized = static_cast<bool>(isInitialized);

        // Release current device reference
        udev_device_unref(device);

        // Increment device counter
        ++index;
      } else {
        // Release devices that don't meet our criteria
        udev_device_unref(device);
      }
    }

    // Set output count
    *count = index;

    // Cleanup udev resources
    udev_enumerate_unref(enumerate);
    udev_unref(udev);

    // Return success if enumeration completed
    return Status::Success;
  }

  /**
   * @brief Releases memory allocated for an array of Device structures.
   *
   * @param devices Double pointer to the array of Device structures to be freed.
   * @param count Number of devices in the array.
   *
   * @note Safe to call with null/empty input (no-op in such cases)
   * @warning The caller must ensure 'count' matches the actual array size
   *          After calling, all pointers to the freed memory become invalid
   */
  void Enumerator::releaseDevices(Struct::Device** devices, const int count) {
    // Early return if devices array is null or already empty
    if (!devices || !*devices) return;

    // First free all individual node strings in each device structure
    for (int i = 0; i < count; ++i) {
      // const_cast is safe here since we're freeing memory we originally allocated
      free(const_cast<char*>((*devices)[i].node));
    }

    // Then free the main devices array
    free(*devices);

    // Finally nullify the caller's pointer to prevent use-after-free
    *devices = nullptr;
  }
} // namespace XCamera::Device

// File Path: xcamera/src/ffi/device/enumerator.cpp

#include "xcamera/xcamera.hpp"

extern "C" {
  /**
   * @brief C-compatible interface for enumerating available video devices
   *
   * @param devices Double pointer to array of Device structures to populate
   * @param count Pointer to store the number of devices found
   * @return Integer status code corresponding to Enumerator::Status enum
   *
   * @note This is the C FFI interface to Enumerator::enumerateDevices()
   * @see XCamera::Device::Enumerator::enumerateDevices()
   */
  int xcamera_device_enumerator_enumerate_devices(
    XCamera::Device::Struct::Device** devices,
    int* count
  ) {
    return static_cast<int>(XCamera::Device::Enumerator::enumerateDevices(devices, count));
  }

  /**
   * @brief C-compatible interface for releasing device memory
   *
   * @param devices Double pointer to array of Device structures to free
   * @param count Number of devices in the array
   *
   * @note This is the C FFI interface to Enumerator::releaseDevices()
   * @warning Devices array pointer will be set to nullptr after release
   * @see XCamera::Device::Enumerator::releaseDevices()
   */
  void xcamera_device_enumerator_release_devices(
    XCamera::Device::Struct::Device** devices,
    const int count
  ) {
    return XCamera::Device::Enumerator::releaseDevices(devices, count);
  }
} // extern "C"

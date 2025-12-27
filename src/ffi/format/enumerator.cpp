// File Path: xcamera/src/ffi/format/enumerator.cpp

#include "xcamera/xcamera.hpp"

// Expose C++ functions to C via `extern "C"` to avoid name mangling
extern "C" {
  /**
   * @brief Enumerates all supported frame intervals (frame rates) for a given pixel format and resolution.
   *
   * This function acts as a C-style wrapper around the C++ `enumerateFrameIntervals` function.
   * It allows calling the C++ function from C code.
   *
   * @param file_descriptor         File descriptor for the video device.
   * @param pixel_format            The FourCC pixel format.
   * @param width                   The frame width in pixels.
   * @param height                  The frame height in pixels.
   * @param frame_intervals         Output pointer to an array of frame intervals.
   * @param frame_intervals_length  Output pointer to the length of the frame intervals array.
   *
   * @return 0 on success, non-zero on failure.
   */
  int xcamera_format_enumerate_frame_intervals(
    const int file_descriptor,
    const __u32 pixel_format,
    const __u32 width,
    const __u32 height,
    v4l2_frmivalenum** frame_intervals,
    int* frame_intervals_length
  ) {
    // Call the C++ function `enumerateFrameIntervals` and return its result as an int
    return static_cast<int>(
      XCamera::Format::Enumerator::enumerateFrameIntervals(
        file_descriptor,
        pixel_format,
        width,
        height,
        frame_intervals,
        frame_intervals_length
      )
    );
  }

  /**
   * @brief Enumerates all supported frame sizes for a given pixel format.
   *
   * This function wraps the C++ function `enumerateFrameSizes` for use in C code.
   *
   * @param file_descriptor        File descriptor for the video device.
   * @param pixel_format           The FourCC pixel format.
   * @param frame_sizes            Output pointer to an array of frame sizes.
   * @param frame_sizes_length     Output pointer to the length of the frame sizes array.
   *
   * @return 0 on success, non-zero on failure.
   */
  int xcamera_format_enumerate_frame_sizes(
    const int file_descriptor,
    const __u32 pixel_format,
    v4l2_frmsizeenum** frame_sizes,
    int* frame_sizes_length
  ) {
    // Call the C++ function `enumerateFrameSizes` and return its result as an int
    return static_cast<int>(
      XCamera::Format::Enumerator::enumerateFrameSizes(
        file_descriptor,
        pixel_format,
        frame_sizes,
        frame_sizes_length
      )
    );
  }

  /**
   * @brief Enumerates all supported pixel format descriptors for the given device.
   *
   * This function wraps the C++ function `enumerateFormatDescriptors` and is exposed for C use.
   *
   * @param file_descriptor           File descriptor for the video device.
   * @param device_capabilities       Capabilities flags of the video device.
   * @param format_descriptors        Output pointer to an array of format descriptors.
   * @param format_descriptors_length Output pointer to the length of the format descriptors array.
   *
   * @return 0 on success, non-zero on failure.
   */
  int xcamera_format_enumerate_format_descriptors(
    const int file_descriptor,
    const __u32 device_capabilities,
    v4l2_fmtdesc** format_descriptors,
    int* format_descriptors_length
  ) {
    // Call the C++ function `enumerateFormatDescriptors` and return its result as an int
    return static_cast<int>(
      XCamera::Format::Enumerator::enumerateFormatDescriptors(
        file_descriptor,
        device_capabilities,
        format_descriptors,
        format_descriptors_length
      )
    );
  }

  /**
   * @brief Releases memory allocated by xcamera_format_enumerate_frame_intervals()
   *
   * @param frame_intervals Pointer to the frame intervals array to release
   */
  void xcamera_format_release_frame_intervals(v4l2_frmivalenum* frame_intervals) {
    XCamera::Format::Enumerator::releaseFrameIntervals(frame_intervals);
  }

  /**
   * @brief Releases memory allocated by xcamera_format_enumerate_frame_sizes()
   *
   * @param frame_sizes Pointer to the frame sizes array to release
   */
  void xcamera_format_release_frame_sizes(v4l2_frmsizeenum* frame_sizes) {
    XCamera::Format::Enumerator::releaseFrameSizes(frame_sizes);
  }

  /**
   * @brief Releases memory allocated by xcamera_format_enumerate_format_descriptors()
   *
   * @param format_descriptors Pointer to the format descriptors array to release
   */
  void xcamera_format_release_format_descriptors(v4l2_fmtdesc* format_descriptors) {
    XCamera::Format::Enumerator::releaseFormatDescriptors(format_descriptors);
  }
} // extern "C"

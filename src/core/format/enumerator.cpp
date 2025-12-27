// File Path: xcamera/src/core/format/enumerator.cpp

#include "xcamera/xcamera.hpp"

namespace XCamera::Format {
  /**
   * @brief Determines appropriate V4L2 buffer type from device capabilities.
   *
   * @param device_capabilities   Bitmask of V4L2_CAP_* flags from v4l2_capability.
   * @param buffer_type           Output pointer to the resolved V4L2_BUF_TYPE_* value.
   *
   * @return Enumerator::Status:
   *         - Success: valid buffer type found.
   *         - InvalidCapabilities: no suitable capabilities detected.
   *
   * @note Prefers multi-planar over single-planar when both are available.
   * @note Checks both output and capture capabilities.
   */
  Enumerator::Status Enumerator::resolveBufferType(
    const __u32 device_capabilities,
    __u32& buffer_type
  ) {
    // First check for video output capabilities (either single or multi-planar)
    if (device_capabilities & V4L2_CAP_VIDEO_OUTPUT || device_capabilities & V4L2_CAP_VIDEO_OUTPUT_MPLANE) {
      // Prefer multi-planar if available, otherwise use single-planar
      buffer_type = device_capabilities & V4L2_CAP_VIDEO_OUTPUT_MPLANE ? V4L2_BUF_TYPE_VIDEO_OUTPUT_MPLANE : V4L2_BUF_TYPE_VIDEO_OUTPUT;
      return Status::Success;
    }

    // Then check for video capture capabilities (either single or multi-planar)
    if (device_capabilities & V4L2_CAP_VIDEO_CAPTURE || device_capabilities & V4L2_CAP_VIDEO_CAPTURE_MPLANE) {
      // Prefer multi-planar if available, otherwise use single-planar
      buffer_type = device_capabilities & V4L2_CAP_VIDEO_CAPTURE_MPLANE ? V4L2_BUF_TYPE_VIDEO_CAPTURE_MPLANE : V4L2_BUF_TYPE_VIDEO_CAPTURE;
      return Status::Success;
    }

    // No valid video capabilities found
    return Status::InvalidCapabilities;
  }

  /**
   * @brief Enumerates all supported frame intervals (frame rates) for the given
   *        pixel format and resolution on a video device.
   *
   * @param file_descriptor         File descriptor of the video device.
   * @param pixel_format            FourCC pixel format.
   * @param width                   Frame width in pixels.
   * @param height                  Frame height in pixels.
   * @param frame_intervals         Output pointer to the allocated array of intervals.
   * @param frame_intervals_length  Output pointer to the number of intervals retrieved.
   *
   * @return Enumerator::Status:
   *         - Success: intervals retrieved successfully.
   *         - InvalidArguments: one or more null output pointers.
   *         - FrameIntervalMemoryAllocationFailed: allocation failed.
   *         - UnableToFetchFrameIntervals: no intervals were retrieved.
   *
   * @note User must free both the allocated array and the length output.
   */
  Enumerator::Status Enumerator::enumerateFrameIntervals(
    const int file_descriptor,
    const __u32 pixel_format,
    const __u32 width,
    const __u32 height,
    v4l2_frmivalenum** frame_intervals,
    int* frame_intervals_length
  ) {
    // Validate output pointers are not null
    if (!frame_intervals || !frame_intervals_length) return Status::InvalidArguments;

    // Reset output pointers to safe default values to prevent dangling pointers
    *frame_intervals = nullptr;
    *frame_intervals_length = 0;

    // Initialize interval counter
    int index = 0;

    // Enumerate all available frame intervals for the given pixel format and resolution
    while (true) {
      // Temporary structure to hold the queried frame interval
      v4l2_frmivalenum frame_interval{};

      // Set the pixel format, width, and height for the query
      frame_interval.pixel_format = pixel_format;
      frame_interval.width = width;
      frame_interval.height = height;

      // Set the current index for enumeration
      frame_interval.index = index;

      // Query the device for the frame interval; break if no more intervals are available
      if (ioctl(file_descriptor, VIDIOC_ENUM_FRAMEINTERVALS, &frame_interval) < 0) break;

      // Allocate or expand memory to hold one more frame interval in the output array
      void* temp_data = std::realloc(*frame_intervals, sizeof(v4l2_frmivalenum) * (index + 1));

      // Return error if memory allocation failed
      if (!temp_data) {
        // Free any previously allocated memory on failure
        free(*frame_intervals);

        // Nullify output pointers to avoid dangling references
        *frame_intervals = nullptr;
        *frame_intervals_length = 0;

        // Return allocation failure status
        return Status::FrameIntervalMemoryAllocationFailed;
      }

      // Update pointer to newly allocated memory block
      *frame_intervals = static_cast<v4l2_frmivalenum*>(temp_data);

      // Store the successfully retrieved frame interval into the allocated array
      (*frame_intervals)[index] = frame_interval;

      // Move to the next index for enumeration
      ++index;
    }

    // Check if no intervals were found
    if (index == 0) {
      // Free allocated memory since no valid intervals were found
      free(*frame_intervals);

      // Nullify pointers to avoid dangling references
      *frame_intervals = nullptr;
      *frame_intervals_length = 0;

      // Return error indicating no frame intervals available
      return Status::UnableToEnumerateFrameIntervals;
    }

    // Store the total number of intervals found
    *frame_intervals_length = index;

    // Return success status
    return Status::Success;
  }

  /**
   * @brief Enumerates all supported frame sizes for the given
   *        pixel format on a video device.
   *
   * @param file_descriptor        File descriptor of the video device.
   * @param pixel_format           FourCC pixel format.
   * @param frame_sizes            Output pointer to the allocated array of sizes.
   * @param frame_sizes_length     Output pointer to the number of sizes retrieved.
   *
   * @return Enumerator::Status:
   *         - Success: sizes retrieved successfully.
   *         - InvalidArguments: one or more null output pointers.
   *         - FrameSizeMemoryAllocationFailed: allocation failed.
   *         - UnableToEnumerateFrameSizes: no sizes were retrieved.
   *
   * @note User must free both the allocated array and the length output.
   */
  Enumerator::Status Enumerator::enumerateFrameSizes(
    const int file_descriptor,
    const __u32 pixel_format,
    v4l2_frmsizeenum** frame_sizes,
    int* frame_sizes_length
  ) {
    // Validate output pointers to prevent null dereferencing
    if (!frame_sizes || !frame_sizes_length) return Status::InvalidArguments;

    // Reset output to safe defaults
    *frame_sizes = nullptr;
    *frame_sizes_length = 0;

    // Initialize size enumeration index
    int index = 0;

    // Enumerate all available frame sizes for the given format
    while (true) {
      // Temporary structure to hold the queried frame size
      v4l2_frmsizeenum frame_size{};

      // Set the pixel format for the query
      frame_size.pixel_format = pixel_format;

      // Set the current index for enumeration
      frame_size.index = index;

      // Query the device for the frame size; break if no more sizes are available
      if (ioctl(file_descriptor, VIDIOC_ENUM_FRAMESIZES, &frame_size) < 0) break;

      // Allocate or expand memory to hold one more frame size in the output array
      void* temp_data = std::realloc(*frame_sizes, sizeof(v4l2_frmsizeenum) * (index + 1));

      // Return error if memory allocation failed
      if (!temp_data) {
        // Free any previously allocated memory on failure
        free(*frame_sizes);

        // Nullify output pointers to avoid dangling references
        *frame_sizes = nullptr;
        *frame_sizes_length = 0;

        // Return allocation failure status
        return Status::FrameSizeMemoryAllocationFailed;
      }

      // Update pointer to newly allocated memory block
      *frame_sizes = static_cast<v4l2_frmsizeenum*>(temp_data);

      // Store the successfully retrieved frame size into the allocated array
      (*frame_sizes)[index] = frame_size;

      // Move to the next index for enumeration
      ++index;
    }

    // Check if no sizes were found
    if (index == 0) {
      // Free allocated memory since no valid sizes were found
      free(*frame_sizes);

      // Nullify pointers to avoid dangling references
      *frame_sizes = nullptr;
      *frame_sizes_length = 0;

      // Return error indicating no frame sizes available
      return Status::UnableToEnumerateFrameSizes;
    }

    // Store number of successfully retrieved frame sizes
    *frame_sizes_length = index;

    // Return success status
    return Status::Success;
  }

  /**
   * @brief Enumerates all supported pixel format descriptors on a video device.
   *
   * @param file_descriptor          File descriptor of the video device.
   * @param device_capabilities      Capabilities flags of the video device.
   * @param format_descriptors       Output pointer to the allocated array of format descriptors.
   * @param format_descriptors_length Output pointer to the number of descriptors retrieved.
   *
   * @return Enumerator::Status:
   *         - Success: descriptors retrieved successfully.
   *         - InvalidArguments: one or more null output pointers.
   *         - FormatDescriptorDataMemoryAllocationFailed: allocation failed.
   *         - UnableToEnumerateFormatDescriptors: no descriptors were retrieved.
   *
   * @note User must free the allocated array and the length output after use.
   */
  Enumerator::Status Enumerator::enumerateFormatDescriptors(
    const int file_descriptor,
    const __u32 device_capabilities,
    v4l2_fmtdesc** format_descriptors,
    int* format_descriptors_length
  ) {
    // Validate output pointers are not null
    if (!format_descriptors || !format_descriptors_length) return Status::InvalidArguments;

    // Reset output pointers to safe defaults to prevent dangling pointers
    *format_descriptors = nullptr;
    *format_descriptors_length = 0;

    // Buffer type to be resolved from device capabilities
    __u32 buffer_type;

    // Resolve buffer type or return error status
    if (const Status status = resolveBufferType(device_capabilities, buffer_type); status != Status::Success) return status;

    // Initialize format descriptor counter
    int index = 0;

    // Enumerate format descriptors until no more formats are returned
    while (true) {
      // Temporary structure to hold the queried format descriptor
      v4l2_fmtdesc format_descriptor{};

      // Set the buffer type for the query (e.g., video capture)
      format_descriptor.type = buffer_type;

      // Set the current index for enumeration
      format_descriptor.index = index;

      // Query the device for the format descriptor; break if no more formats are available
      if (ioctl(file_descriptor, VIDIOC_ENUM_FMT, &format_descriptor) < 0) break;

      // Allocate or expand memory to hold one more format descriptor in the output array
      void* temp_data = std::realloc(*format_descriptors, sizeof(v4l2_fmtdesc) * (index + 1));

      // Return error if memory allocation failed
      if (!temp_data) {
        // Free any previously allocated memory on failure
        free(*format_descriptors);

        // Nullify output pointers to avoid dangling references
        *format_descriptors = nullptr;
        *format_descriptors_length = 0;

        // Return allocation failure status
        return Status::FormatDescriptorMemoryAllocationFailed;
      }

      // Update pointer to newly allocated memory block
      *format_descriptors = static_cast<v4l2_fmtdesc*>(temp_data);

      // Store the successfully retrieved format descriptor into the allocated array
      (*format_descriptors)[index] = format_descriptor;

      // Move to the next index for enumeration
      ++index;
    }

    // Check if no descriptors were found
    if (index == 0) {
      // Free allocated memory since no valid descriptors were found
      free(*format_descriptors);

      // Nullify pointers to avoid dangling references
      *format_descriptors = nullptr;
      *format_descriptors_length = 0;

      // Return error indicating no format descriptors available
      return Status::UnableToEnumerateFormatDescriptors;
    }

    // Store the total number of descriptors found
    *format_descriptors_length = index;

    // Return success status
    return Status::Success;
  }

  /**
   * @brief Releases memory allocated for frame intervals array.
   *
   * @param frame_intervals Array of frame intervals to release.
   */
  void Enumerator::releaseFrameIntervals(v4l2_frmivalenum* frame_intervals) {
    free(frame_intervals);
  }

  /**
   * @brief Releases memory allocated for frame sizes array.
   *
   * @param frame_sizes Array of frame sizes to release.
   */
  void Enumerator::releaseFrameSizes(v4l2_frmsizeenum* frame_sizes) {
    free(frame_sizes);
  }

  /**
   * @brief Releases memory allocated for format descriptors array.
   *
   * @param format_descriptors Array of format descriptors to release.
   */
  void Enumerator::releaseFormatDescriptors(v4l2_fmtdesc* format_descriptors) {
    free(format_descriptors);
  }
} // namespace XCamera::Format

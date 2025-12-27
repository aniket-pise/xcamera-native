// File Path: xcamera/include/xcamera/internal/format/enumerator.hpp

#pragma once

#ifndef XCAMERA_FORMAT_ENUMERATOR_HPP
#define XCAMERA_FORMAT_ENUMERATOR_HPP

namespace XCamera::Format {
  /**
   * @brief Facilitates enumeration of supported video formats and configurations.
   *
   * This class provides methods to query and retrieve all supported:
   * - Pixel formats
   * - Frame sizes
   * - Frame intervals (framerates)
   * for a given V4L2 device, using standard ioctl-based queries.
   *
   * @note All enumeration methods dynamically allocate memory for result arrays.
   *       The caller is responsible for freeing the allocated memory once done.
   */
  class Enumerator {
    public:
      /**
       * @brief Status codes for format enumeration operations.
       *
       * These codes represent specific success or error conditions that may occur
       * during enumeration. They are designed to be FFI-compatible and extensible.
       */
      enum class Status {
        Success                                           = 0x000000, ///< Operation completed successfully
        InvalidArguments                                  = 0x000001, ///< One or more null or invalid arguments were provided
        InvalidCapabilities                               = 0x000002, ///< Device does not support required video capabilities
        FormatDescriptorMemoryAllocationFailed            = 0x000003, ///< Memory allocation for format descriptors failed
        UnableToEnumerateFormatDescriptors                = 0x000004, ///< No valid format descriptors could be enumerated
        FrameSizeMemoryAllocationFailed                   = 0x000005, ///< Memory allocation for frame sizes failed
        UnableToEnumerateFrameSizes                       = 0x000006, ///< No valid frame sizes could be enumerated
        FrameIntervalMemoryAllocationFailed               = 0x000007, ///< Memory allocation for frame intervals failed
        UnableToEnumerateFrameIntervals                   = 0x000008  ///< No valid frame intervals could be enumerated
      };

      /**
       * @brief Enumerates all supported frame intervals (frame rates) for the given pixel format and resolution.
       *
       * @param file_descriptor         File descriptor for an open video device.
       * @param pixel_format            FourCC pixel format code.
       * @param width                   Frame width in pixels.
       * @param height                  Frame height in pixels.
       * @param frame_intervals         Output pointer to dynamically allocated array of frame intervals.
       * @param frame_intervals_length  Output pointer to store number of intervals returned.
       *
       * @return Enumerator::Status indicating result of the operation.
       *
       * @note Caller must free the memory pointed to by frame_intervals after use.
       */
      static Status enumerateFrameIntervals(
        int file_descriptor,
        __u32 pixel_format,
        __u32 width,
        __u32 height,
        v4l2_frmivalenum** frame_intervals,
        int* frame_intervals_length
      );

      /**
       * @brief Enumerates all supported frame sizes for the given pixel format.
       *
       * @param file_descriptor     File descriptor for an open video device.
       * @param pixel_format        FourCC pixel format code.
       * @param frame_sizes         Output pointer to dynamically allocated array of frame sizes.
       * @param frame_sizes_length  Output pointer to store number of sizes returned.
       *
       * @return Enumerator::Status indicating result of the operation.
       *
       * @note Caller must free the memory pointed to by frame_sizes after use.
       */
      static Status enumerateFrameSizes(
        int file_descriptor,
        __u32 pixel_format,
        v4l2_frmsizeenum** frame_sizes,
        int* frame_sizes_length
      );

      /**
       * @brief Enumerates all supported pixel format descriptors for the video device.
       *
       * @param file_descriptor           File descriptor for an open video device.
       * @param device_capabilities       Capability bitmask from the device (V4L2_CAP_*).
       * @param format_descriptors        Output pointer to dynamically allocated array of format descriptors.
       * @param format_descriptors_length Output pointer to store number of descriptors returned.
       *
       * @return Enumerator::Status indicating result of the operation.
       *
       * @note Caller must free the memory pointed to by format_descriptors after use.
       */
      static Status enumerateFormatDescriptors(
        int file_descriptor,
        __u32 device_capabilities,
        v4l2_fmtdesc** format_descriptors,
        int* format_descriptors_length
      );

      /**
       * @brief Releases memory allocated for frame intervals array.
       *
       * @param frame_intervals Array of frame intervals to release.
       */
      static void releaseFrameIntervals(v4l2_frmivalenum* frame_intervals);

      /**
       * @brief Releases memory allocated for frame sizes array.
       *
       * @param frame_sizes Array of frame sizes to release.
       */
      static void releaseFrameSizes(v4l2_frmsizeenum* frame_sizes);

      /**
       * @brief Releases memory allocated for format descriptors array.
       *
       * @param format_descriptors Array of format descriptors to release.
       */
      static void releaseFormatDescriptors(v4l2_fmtdesc* format_descriptors);

    private:
      /**
       * @brief Resolves appropriate V4L2 buffer type from the device capabilities.
       *
       * Prefers multi-planar types if both single and multi-planar are available.
       * Checks both output and capture video paths.
       *
       * @param device_capabilities Bitmask of V4L2_CAP_* flags from v4l2_capability.
       * @param[out] buffer_type    Output for resolved V4L2_BUF_TYPE_* value.
       *
       * @return Enumerator::Status indicating success or capability mismatch.
       */
      static Status resolveBufferType(
        __u32 device_capabilities,
        __u32& buffer_type
      );
  };
} // namespace XCamera::Format

#endif // XCAMERA_FORMAT_ENUMERATOR_HPP

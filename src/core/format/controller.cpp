// File Path: xcamera/src/core/format/controller.cpp

#include "xcamera/xcamera.hpp"

namespace XCamera {
  /**
   * @brief Converts a raw video frame from various supported pixel formats
   *        into ARGB format using libyuv conversion functions.
   *
   * This function validates both the input frame and its associated
   * V4L2 pixel format structure, determines the source pixel format, and
   * performs the appropriate color space conversion to produce ARGB-formatted
   * output. It supports multiple pixel formats defined in Video4Linux2 (V4L2),
   * including RGB, YUV, NV12, NV21, MJPEG, and other common variants.
   * For formats requiring intermediate transformations, temporary buffers
   * are allocated and safely released upon completion.
   *
   * @param frame      Pointer to the input frame structure containing
   *                   raw frame data and pre-allocated ARGB output buffer.
   * @param rawFormat  Reference to a V4L2 pixel format structure describing
   *                   the frame's dimensions, stride, and FourCC pixel format.
   *
   * @return Controller::Status:
   *         - Success: Frame conversion to ARGB completed successfully.
   *         - InvalidArguments: One or more input arguments are null or invalid.
   *         - UnsupportedPixelFormat: The specified pixel format is not supported for conversion.
   *
   * @note
   * - The `frame` parameter must be non-null and contain a valid raw.data
   *   with corresponding raw.dataSize.
   * - The `rawFormat` parameter must describe a supported V4L2 pixel format.
   * - The `frame->argb.data` must be pre-allocated with sufficient space
   *   to hold the converted ARGB data (width × height × 4 bytes).
   * - Intermediate buffers, if allocated, are automatically released after use.
   * - No exceptions are thrown; all errors are reported via the returned status code.
   */
  Format::Controller::Status Format::Controller::convertFrameToARGB(
    const Stream::Struct::XCameraFrame* frame,
    const v4l2_pix_format &rawFormat
  ) {
    // Validate that the raw frame buffer exists and contains data; return error if missing or empty.
    if (!frame->raw.data || frame->raw.size == 0) {
      return Status::InvalidArguments;
    }

    // Convert the width and height from unsigned short to int for processing.
    const int width = static_cast<int>(rawFormat.width);
    const int height = static_cast<int>(rawFormat.height);

    // Switch case to handle different pixel formats and convert them to ARGB.
    switch (rawFormat.pixelformat) {
      case V4L2_PIX_FMT_ARGB2101010:
        // Convert ARGB2101010 format to ARGB using libyuv function.
        if (libyuv::AR30ToARGB(
          frame->raw.data,
          width * 4,
          frame->argb.data,
          width * 4,
          width,
          height
        ) == 0) {
          return Status::Success;
        }
        break;
      case V4L2_PIX_FMT_ARGB32:
        // Convert ARGB32 format to ARGB using libyuv function.
        if (libyuv::ARGBCopy(
          frame->raw.data,
          width * 4,
          frame->argb.data,
          width * 4,
          width,
          height
        ) == 0) {
          return Status::Success;
        }
        break;
      case V4L2_PIX_FMT_AYUV32: {
        // Calculate the total number of pixels (Y plane size) for the frame.
        const int dimension = width * height;

        // Allocate buffer for NV12 format (Y plane + interleaved UV plane).
        std::vector<__u8> intermediateBuffer(static_cast<size_t>(dimension) * 3 / 2);

        // Convert AYUV32 to NV12 format.
        if (libyuv::AYUVToNV12(
          frame->raw.data,
          width * 4,
          intermediateBuffer.data(),
          width,
          intermediateBuffer.data() + dimension,
          width,
          width,
          height
        ) == 0) {
          // Convert NV12 format to ARGB.
          if (libyuv::NV12ToARGB(
            intermediateBuffer.data(),
            width,
            intermediateBuffer.data() + dimension,
            width,
            frame->argb.data,
            width * 4,
            width,
            height
          ) == 0) {
            return Status::Success;
          }
        }
        break;
      }
      case V4L2_PIX_FMT_BGR24: {
        // Calculate stride for source and destination
        const int src_stride = width * 3;
        const int dst_stride = width * 4;

        // Iterate through each row of the image
        for (int y = 0; y < height; y++) {
          // Get pointer to the current row in source BGR24 data
          const uint8_t* src_row = frame->raw.data + y * src_stride;

          // Get pointer to the current row in destination ARGB data
          uint8_t* dst_row = frame->argb.data + y * dst_stride;

          // Process each pixel in the current row
          for (int x = 0; x < width; x++) {
            // Extract BGR components from source
            const uint8_t B = src_row[0];
            const uint8_t G = src_row[1];
            const uint8_t R = src_row[2];

            // Convert to ARGB format
            dst_row[0] = 255; // Alpha
            dst_row[1] = R;   // Red
            dst_row[2] = G;   // Green
            dst_row[3] = B;   // Blue

            // Move to next pixel
            src_row += 3;
            dst_row += 4;
          }
        }
        return Status::Success;
      }
      case V4L2_PIX_FMT_BGR32: {
        // Calculate stride for source and destination
        const int src_stride = width * 4;
        const int dst_stride = width * 4;

        // Iterate through each row of the image
        for (int y = 0; y < height; y++) {
          // Get pointer to the current row in source BGR32 data
          const uint8_t* src_row = frame->raw.data + y * src_stride;

          // Get pointer to the current row in destination ARGB data
          uint8_t* dst_row = frame->argb.data + y * dst_stride;

          // Process each pixel in the current row
          for (int x = 0; x < width; x++) {
            // Convert BGR32 to ARGB
            dst_row[0] = src_row[3];  // Alpha
            dst_row[1] = src_row[2];  // Red
            dst_row[2] = src_row[1];  // Green
            dst_row[3] = src_row[0];  // Blue

            // Move to next pixel
            src_row += 4;
            dst_row += 4;
          }
        }
        return Status::Success;
      }
      case V4L2_PIX_FMT_BGR48: {
        // Calculate stride for source and destination
        const int src_stride = width * 6;
        const int dst_stride = width * 4;

        // Determine endianness once outside the loops
        const bool bigEndian = isBigEndian();

        // Iterate through each row of the image
        for (int y = 0; y < height; y++) {
          // Get pointer to the current row in source BGR48 data
          const uint8_t* src_row = frame->raw.data + y * src_stride;

          // Get pointer to the current row in destination ARGB data
          uint8_t* dst_row = frame->argb.data + y * dst_stride;

          // Process each pixel in the current row
          for (int x = 0; x < width; x++) {
            // Declare variables for 16-bit BGR components
            uint16_t B, G, R;

            // Extract 16-bit components based on system endianness
            if (bigEndian) {
              // Big-endian byte order: Most Significant Byte first
              B = (src_row[0] << 8) | src_row[1];
              G = (src_row[2] << 8) | src_row[3];
              R = (src_row[4] << 8) | src_row[5];
            } else {
              // Little-endian byte order: Least Significant Byte first
              B = (src_row[1] << 8) | src_row[0];
              G = (src_row[3] << 8) | src_row[2];
              R = (src_row[5] << 8) | src_row[4];
            }

            // Convert 16-bit components to 8-bit and store in ARGB format
            dst_row[0] = 255;                           // Alpha
            dst_row[1] = static_cast<uint8_t>(R >> 8);  // Red
            dst_row[2] = static_cast<uint8_t>(G >> 8);  // Green
            dst_row[3] = static_cast<uint8_t>(B >> 8);  // Blue

            // Move to next pixel
            src_row += 6;
            dst_row += 4;
          }
        }
        return Status::Success;
      }
      case V4L2_PIX_FMT_BGRA32:
        // Convert BGRA32 format to ARGB.
        if (libyuv::BGRAToARGB(
          frame->raw.data,
          width * 4,
          frame->argb.data,
          width * 4,
          width,
          height
        ) == 0) {
          return Status::Success;
        }
        break;
      case V4L2_PIX_FMT_GREY:
        // Convert GREY format (I400) to ARGB using libyuv function.
        if (libyuv::I400ToARGB(
          frame->raw.data,
          width,
          frame->argb.data,
          width * 4,
          width,
          height
        ) == 0) {
          return Status::Success;
        }
        break;
      case V4L2_PIX_FMT_MJPEG:
        // Convert MJPEG format to ARGB using libyuv function.
        if (libyuv::MJPGToARGB(
          frame->raw.data,
          frame->raw.size,
          frame->argb.data,
          width * 4,
          width,
          height,
          width,
          height
        ) == 0) {
          return Status::Success;
        }
        break;
      case V4L2_PIX_FMT_MM21: {
        // Calculate total number of pixels (Y plane size)
        const int dimension = width * height;

        // Allocate intermediate buffer for NV12 (Y plane + interleaved UV plane)
        std::vector<__u8> intermediateBuffer(static_cast<size_t>(dimension) * 3 / 2);

        // Convert MM21 format to NV12.
        if (libyuv::MM21ToNV12(
          frame->raw.data,
          width,
          frame->raw.data + dimension,
          width,
          intermediateBuffer.data(),
          width,
          intermediateBuffer.data() + dimension,
          width,
          width,
          height
        ) == 0) {
          // Convert NV12 format to ARGB.
          if (libyuv::NV12ToARGB(
            intermediateBuffer.data(),
            width,
            intermediateBuffer.data() + dimension,
            width,
            frame->argb.data,
            width * 4,
            width,
            height
          ) == 0) {
            return Status::Success;
          }
        }
        break;
      }
      case V4L2_PIX_FMT_NV12:
        // Convert NV12 format to ARGB.
        if (libyuv::NV12ToARGB(
          frame->raw.data,
          width,
          frame->raw.data + width * height,
          width,
          frame->argb.data,
          width * 4,
          width,
          height
        ) == 0) {
          return Status::Success;
        }
        break;
      case V4L2_PIX_FMT_NV21:
        // Convert NV21 format to ARGB.
        if (libyuv::NV21ToARGB(
          frame->raw.data,
          width,
          frame->raw.data + width * height,
          width,
          frame->argb.data,
          width * 4,
          width,
          height
        ) == 0) {
          return Status::Success;
        }
        break;
      case V4L2_PIX_FMT_RGB24:
        // Convert RGB24 format to ARGB.
        if (libyuv::RGB24ToARGB(
          frame->raw.data,
          width * 3,
          frame->argb.data,
          width * 4,
          width,
          height
        ) == 0) {
          return Status::Success;
        }
        break;
      case V4L2_PIX_FMT_RGB32:
        // Convert RGB32 format to ARGB.
        if (libyuv::RGBAToARGB(
          frame->raw.data,
          width * 4,
          frame->argb.data,
          width * 4,
          width,
          height
        ) == 0) {
          return Status::Success;
        }
        break;
      case V4L2_PIX_FMT_RGB565:
        // Convert RGB565 format to ARGB.
        if (libyuv::RGB565ToARGB(
          frame->raw.data,
          width * 2,
          frame->argb.data,
          width * 4,
          width,
          height
        ) == 0) {
          return Status::Success;
        }
        break;
      case V4L2_PIX_FMT_UYVY:
        // Convert UYVY format to ARGB.
        if (libyuv::UYVYToARGB(
          frame->raw.data,
          width * 2,
          frame->argb.data,
          width * 4,
          width,
          height
        ) == 0) {
          return Status::Success;
        }
        break;
      case V4L2_PIX_FMT_YUV420: {
        // Calculate the stride and dimension for the buffer.
        const int stride = width / 2;
        const int dimension = width * height;

        // Convert YUV420 (I420) format to ARGB.
        if (libyuv::I420ToARGB(
          frame->raw.data,
          width,
          frame->raw.data + dimension,
          stride,
          frame->raw.data + dimension + stride * (height / 2),
          stride,
          frame->argb.data,
          width * 4,
          width,
          height
        ) == 0) {
          return Status::Success;
        }
        break;
      }
      case V4L2_PIX_FMT_YUV422P: {
        // Calculate the stride and dimension for the buffer.
        const int stride = width / 2;
        const int dimension = width * height;

        // Convert YUV422P format to ARGB.
        if (libyuv::I422ToARGB(
          frame->raw.data,
          width,
          frame->raw.data + dimension,
          stride,
          frame->raw.data + dimension + stride * height,
          stride,
          frame->argb.data,
          width * 4,
          width,
          height
        ) == 0) {
          return Status::Success;
        }
        break;
      }
      case V4L2_PIX_FMT_YUYV:
        // Convert YUYV format to ARGB.
        if (libyuv::YUY2ToARGB(
          frame->raw.data,
          width * 2,
          frame->argb.data,
          width * 4,
          width,
          height
        ) == 0) {
          return Status::Success;
        }
        break;
      default:
        // Return unsupported pixel format status for unknown formats.
        return Status::UnsupportedPixelFormat;
    }

    // Return unsupported pixel format status for unknown formats.
    return Status::UnsupportedPixelFormat;
  }
} // namespace XCamera::Format

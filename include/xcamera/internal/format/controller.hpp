// File Path: xcamera/include/xcamera/internal/format/controller.hpp

#pragma once

#ifndef XCAMERA_FORMAT_CONTROLLER_HPP
#define XCAMERA_FORMAT_CONTROLLER_HPP

#include <cstdint>

#include "xcamera/internal/stream/controller.hpp"

namespace XCamera::Format {
  /**
   * @brief Handles pixel format conversions and frame data transformations.
   *
   * The Controller class provides functionality for converting raw video frame
   * data between supported pixel formats and ARGB representation. It acts as
   * a bridge between format enumeration and frame streaming components.
   *
   * @note This class focuses on software-based frame conversion routines and
   *       does not interact with hardware accelerators.
   */
  class Controller {
    public:
      /**
       * @brief Status codes for format conversion operations.
       *
       * These codes represent specific success or failure conditions that can
       * occur during pixel format or frame conversion.
       */
      enum class Status {
        Success                           = 0x000000, ///< Operation completed successfully
        InvalidArguments                  = 0x000001, ///< One or more null or invalid arguments were provided
        UnsupportedPixelFormat            = 0x000002, ///< The specified pixel format is not supported for conversion
        InsufficientMemory                = 0x000003, ///< Memory allocation failed or insufficient memory for output
      };

      /**
       * @brief Converts a camera frame's pixel data to ARGB format.
       *
       * This method provides a unified interface for pixel format conversion.
       * It validates the input frame and its associated pixel format, then performs
       * the necessary transformations to produce ARGB-formatted pixel data.
       *
       * @param frame       Pointer to the input XCameraFrame structure containing
       *                    both raw and ARGB frame buffers.
       * @param rawFormat   Reference to the V4L2 pixel format structure that
       *                    describes the frame’s dimensions, stride, and pixel
       *                    format (FourCC code).
       *
       * @return Controller::Status indicating the result of the conversion.
       *
       * @note The [frame] parameter must be non-null and contain valid raw frame data.
       *       The [rawFormat] parameter must describe a supported pixel format.
       *       Upon successful conversion, the ARGB-formatted data will be stored
       *       in the frame’s ARGB buffer.
       */
      static Status convertFrameToARGB(
        const Stream::Struct::XCameraFrame* frame,
        const v4l2_pix_format& rawFormat
      );

    private:
      /// @brief Checks if the system is using big-endian byte order.
      ///
      /// This function determines the endianness of the current system at compile time.
      /// It checks predefined macros by the compiler to identify whether the system is big-endian.
      ///
      /// @return true if the system is big-endian, false otherwise (little-endian or unknown).
      static bool isBigEndian() {
        // Check if the __BYTE_ORDER__ macro is defined and equals __ORDER_BIG_ENDIAN__,
        // which indicates the system is big-endian at compile time.
        #if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
          // System defines __BYTE_ORDER__ as big-endian, return true.
          return true;

        // Alternatively, check if the __BIG_ENDIAN__ macro is defined by the compiler.
        #elif defined(__BIG_ENDIAN__)
          // System defines __BIG_ENDIAN__, return true for big-endian systems.
          return true;

        // If none of the above macros are defined, perform a runtime check by using a union
        // to inspect the byte order of a 32-bit integer.
        #else
          static constexpr union {
            uint32_t i;             // 32-bit integer.
            uint8_t c[4];           // Array of 4 bytes representing the integer.
          } test = {0x01020304};  // Initialize the integer with a known pattern (0x01020304).

          // The first byte (test.c[0]) will contain 0x01 if the system is big-endian.
          // In little-endian systems, the first byte will contain 0x04.
          return test.c[0] == 0x01;
        #endif
      }
  };
} // namespace XCamera::Format

#endif // XCAMERA_FORMAT_CONTROLLER_HPP

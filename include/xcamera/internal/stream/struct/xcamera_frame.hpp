// File Path: xcamera/include/xcamera/internal/stream/struct/xcamera_frame.hpp

#pragma once

#ifndef XCAMERA_STREAM_STRUCT_XCAMERA_FRAME_HPP
#define XCAMERA_STREAM_STRUCT_XCAMERA_FRAME_HPP

#include "xcamera/internal/stream/struct/frame_buffer.hpp"

namespace XCamera::Stream::Struct {
  /**
   * @struct XCameraFrame
   * @brief Represents a single video frame and its ARGB-converted counterpart.
   *
   * The `XCameraFrame` structure encapsulates both the raw frame as captured
   * from the video device and its ARGB-converted version for rendering or
   * processing. This abstraction simplifies frame management during camera
   * streaming pipelines.
   */
  struct XCameraFrame {
    /**
     * @brief The raw captured video frame data.
     *
     * Contains the unprocessed frame buffer and its size as received directly
     * from the video capture device or streaming source.
     *
     * @note The raw frame format depends on the V4L2 pixel format used
     *       (e.g., YUYV, NV12, MJPEG, etc.).
     */
    FrameBuffer raw;

    /**
     * @brief The ARGB-converted version of the captured frame.
     *
     * Holds the color-converted ARGB32 representation of the corresponding
     * raw frame, typically generated through software-based color conversion.
     *
     * @note This frame is populated after successful format conversion and
     *       is intended for display, rendering, or post-processing tasks.
     */
    FrameBuffer argb;
  };
} // namespace XCamera::Stream::Struct

#endif // XCAMERA_STREAM_STRUCT_XCAMERA_FRAME_HPP

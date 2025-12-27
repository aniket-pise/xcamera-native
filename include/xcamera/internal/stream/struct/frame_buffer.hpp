// File Path: xcamera/include/xcamera/internal/stream/struct/frame_buffer.hpp

#pragma once

#ifndef XCAMERA_STREAM_STRUCT_FRAME_BUFFER_HPP
#define XCAMERA_STREAM_STRUCT_FRAME_BUFFER_HPP

#include <linux/types.h>

namespace XCamera::Stream::Struct {
  /**
   * @brief Represents a single frame buffer and its associated size.
   *
   * This structure serves as a lightweight container for a raw video frame
   * captured from a streaming source. It stores a pointer to the frame’s
   * data buffer and its total size in bytes, typically used for frame
   * transport, buffering, or processing operations within the streaming pipeline.
   */
  struct FrameBuffer {
    /**
     * @brief Pointer to the raw frame data buffer.
     *
     * This points to the memory region containing the raw video frame data
     * as captured by the device or streaming source.
     *
     * @note Memory allocation and deallocation are the caller’s responsibility.
     *       Set to nullptr if no valid data is available.
     */
    __u8* data = nullptr;

    /**
     * @brief Size of the frame buffer in bytes.
     *
     * Indicates the total number of bytes occupied by the frame data.
     * A value of 0 signifies that no frame data is currently present.
     */
    __u32 size = 0;
  };
} // namespace XCamera::Stream::Struct

#endif // XCAMERA_STREAM_STRUCT_FRAME_BUFFER_HPP

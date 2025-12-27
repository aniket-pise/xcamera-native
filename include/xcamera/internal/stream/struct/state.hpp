// File Path: xcamera/include/xcamera/internal/stream/struct/state.hpp

#pragma once

#ifndef XCAMERA_STREAM_STRUCT_STATE_HPP
#define XCAMERA_STREAM_STRUCT_STATE_HPP

#include "xcamera/xcamera.hpp"

namespace XCamera::Stream::Struct {
  /**
   * @brief Represents the current state and configuration of the video streaming session.
   *
   * The State structure maintains the active buffer set, frame format, and
   * streaming status of a video capture session. It acts as a control container
   * used by the streaming subsystem to manage buffer allocation, frame access,
   * and data flow between the video device and processing layers.
   */
  struct State {
    /**
     * @brief Pointer to an array of frame buffers used for streaming.
     *
     * Each element in the array represents a frame buffer allocated for video
     * capture. These buffers are typically memory-mapped or user-allocated and
     * used cyclically during continuous video streaming.
     *
     * @note The number of valid entries in this array is defined by `buffer_count`.
     *       Memory allocation and deallocation are handled externally.
     */
    FrameBuffer* buffers = nullptr;

    /**
     * @brief Number of allocated frame buffers.
     *
     * Indicates the total number of available frame buffers for the active
     * streaming session. A value of 0 means no buffers are currently allocated.
     */
    __u32 buffer_count = 0;

    /**
     * @brief Describes the pixel format and dimensions of the captured frames.
     *
     * Holds metadata such as width, height, and pixel format (FourCC code)
     * for the active video stream, based on the V4L2 (Video4Linux2) format
     * configuration used by the capture device.
   */
    v4l2_pix_format format = {};

    /**
     * @brief Indicates whether video streaming is currently active.
     *
     * This flag reflects the operational state of the streaming process:
     * - `true`  → Streaming is active and frames are being captured.
     * - `false` → Streaming is stopped or paused.
     */
    bool streaming = false;
  };
} // namespace XCamera::Stream::Struct

#endif // XCAMERA_STREAM_STRUCT_STATE_HPP

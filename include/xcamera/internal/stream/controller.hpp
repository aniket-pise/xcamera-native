// File Path: xcamera/include/xcamera/internal/stream/controller.hpp

#pragma once

#ifndef XCAMERA_STREAM_CONTROLLER_HPP
#define XCAMERA_STREAM_CONTROLLER_HPP

#include "xcamera/internal/stream/struct/xcamera_frame.hpp"
#include "xcamera/internal/stream/struct/state.hpp"

namespace XCamera::Stream {
  /**
   * @brief Manages the lifecycle and operations of the video streaming pipeline.
   *
   * The Controller class provides an interface for initializing, starting,
   * capturing, and stopping a video stream using a V4L2-based device. It handles
   * buffer management, memory mapping, and frame acquisition while maintaining
   * synchronization between device I/O and software-level data structures.
   *
   * @note This class focuses on low-level stream control and is designed to be
   *       used by higher-level modules responsible for frame processing or format
   *       conversion.
   */
  class Controller {
    public:
      /**
       * @brief Status codes representing various outcomes of streaming operations.
       *
       * Each value corresponds to a specific result or failure mode encountered
       * during V4L2 device operations such as buffer allocation, streaming control,
       * or frame capture.
       */
      enum class Status {
        Success                = 0x000000, ///< Operation completed successfully
        InvalidArgument        = 0x000001, ///< One or more input parameters were invalid or null
        SetFormatError         = 0x000002, ///< Failed to set the desired frame format on the device
        UnexpectedDataError    = 0x000003, ///< Received unexpected or corrupted frame data
        FormatConversionError  = 0x000004, ///< Error occurred during pixel format conversion
        RequestBufferError     = 0x000005, ///< Failed to request video buffers from the device
        QueryBufferError       = 0x000006, ///< Failed to query buffer information from the device
        InsufficientMemory     = 0x000007, ///< Not enough memory available for buffer allocation
        MemoryMapFailure       = 0x000008, ///< Failed to memory-map device buffers
        QueueBufferError       = 0x000009, ///< Failed to queue buffer for video capture
        StreamOnError          = 0x00000A, ///< Failed to start the video stream
        NoFrameAvailable       = 0x00000B, ///< No new frame available within the timeout period
        DequeueBufferError     = 0x00000C, ///< Failed to dequeue a frame buffer from the device
        StreamOffError         = 0x00000D, ///< Failed to stop the video stream
      };

      /**
       * @brief Initializes the video streaming state and associated buffers.
       *
       * This method configures the video device, allocates buffers, and prepares
       * the internal state structures required for frame capture operations.
       *
       * @param file_descriptor  File descriptor of the opened V4L2 video device.
       * @param frame            Pointer to the FramePacket structure used to hold frame data.
       * @param state            Pointer to the State structure representing current stream configuration.
       *
       * @return Controller::Status indicating the result of the initialization.
       *
       * @note This must be called before starting the stream. On failure, allocated
       *       resources should be released using dispose().
       */
      static Status init(
        int file_descriptor,
        Struct::XCameraFrame* frame,
        Struct::State* state
      );

      /**
       * @brief Starts video streaming on the specified device.
       *
       * This function activates the streaming mode, queues available buffers,
       * and begins continuous frame capture.
       *
       * @param file_descriptor  File descriptor of the opened V4L2 video device.
       * @param state            Pointer to the State structure containing stream configuration.
       *
       * @return Controller::Status indicating the result of the operation.
       *
       * @note Must be called after a successful init() call.
       */
      static Status startStream(
        int file_descriptor,
        Struct::State* state
      );

      /**
       * @brief Captures a single video frame from the streaming device.
       *
       * This function waits for a frame to be available, retrieves it from the
       * device buffer queue, and stores its data in the provided FramePacket.
       *
       * @param file_descriptor  File descriptor of the opened V4L2 video device.
       * @param frame            Pointer to the FramePacket structure to store captured frame data.
       * @param state            Pointer to the current streaming State structure.
       * @param timeout_ms       Timeout in milliseconds for waiting on a frame.
       *
       * @return Controller::Status indicating the result of the frame capture.
       *
       * @note If no frame is captured within the timeout, NoFrameAvailable is returned.
       */
      static Status captureFrame(
        int file_descriptor,
        Struct::XCameraFrame* frame,
        const Struct::State* state,
        int timeout_ms
      );

      /**
       * @brief Stops the active video stream.
       *
       * This method disables streaming mode on the device and clears any queued buffers.
       *
       * @param file_descriptor  File descriptor of the opened V4L2 video device.
       * @param state            Pointer to the current streaming State structure.
       *
       * @return Controller::Status indicating success or failure of the stop operation.
       *
       * @note Should be called before cleanup to ensure the stream stops gracefully.
       */
      static Status stopStream(
        int file_descriptor,
        Struct::State* state
      );

      /**
       * @brief Releases all resources and resets streaming state.
       *
       * This function frees allocated buffers, clears internal state structures,
       * and ensures that all resources used during streaming are properly disposed.
       *
       * @param frame         Pointer to the FramePacket structure to be cleared.
       * @param state         Pointer to the State structure to be reset.
       *
       * @note This should be called at the end of the streaming session or upon
       *       encountering an unrecoverable error.
       */
      static void dispose(
        Struct::XCameraFrame* frame,
        Struct::State* state
      );
  };
} // namespace XCamera::Stream

#endif // XCAMERA_STREAM_CONTROLLER_HPP

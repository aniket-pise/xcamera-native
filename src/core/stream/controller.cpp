// File Path: xcamera/src/core/stream/controller.cpp

#include "xcamera/xcamera.hpp"

namespace XCamera::Stream {
  /**
   * @brief Initializes the video streaming environment by configuring the camera device,
   *        setting up memory-mapped buffers, and preparing ARGB frame storage.
   *
   * This function configures the video capture format using the provided V4L2 file descriptor,
   * allocates and memory-maps video buffers, and initializes internal state tracking structures.
   * It ensures that the device is properly configured to begin streaming and that both raw and
   * converted frame buffers are allocated for subsequent frame capture and color conversion.
   *
   * @param file_descriptor  The file descriptor representing the opened V4L2 camera device.
   * @param frame            Pointer to the frame packet structure used to store raw and ARGB frames.
   * @param state            Pointer to the state structure that maintains streaming information,
   *                         format configuration, and memory-mapped buffer metadata.
   *
   * @return Controller::Status:
   *         - Success: Initialization completed successfully; device is ready for streaming.
   *         - InvalidArgument: One or more input parameters are null or invalid.
   *         - SetFormatError: Failed to set the desired video capture format.
   *         - RequestBufferError: Failed to allocate or request video buffers from the driver.
   *         - QueryBufferError: Unable to retrieve buffer metadata during initialization.
   *         - InsufficientMemory: Memory allocation failed for internal frame or ARGB buffers.
   *         - MemoryMapFailure: One or more buffers could not be memory-mapped properly.
   *         - QueueBufferError: Failed to enqueue buffers for video capture.
   *
   * @note
   * - The `file_descriptor` must correspond to a valid, opened V4L2 device node (e.g., `/dev/video0`).
   * - The `state` structure must be pre-initialized with a valid `v4l2_pix_format` containing width,
   *   height, and pixel format details.
   * - The `frame->argb.buffer` will be dynamically allocated within this function.
   * - On failure, all allocated memory and mapped buffers are released automatically via `dispose()`.
   * - This function does not start streaming; use `startStream()` to begin frame capture.
   */
  Controller::Status Controller::init(
    const int file_descriptor,
    Struct::XCameraFrame* frame,
    Struct::State* state
  ) {
    // Validate input arguments
    if (file_descriptor < 0 || !frame || !state) {
      return Status::InvalidArgument;
    }

    // Validate video format parameters
    if (state->format.pixelformat == 0 || state->format.width == 0 || state->format.height == 0) {
      return Status::InvalidArgument;
    }

    // Create and initialize V4L2 format structure
    v4l2_format format = {};

    // Set format type and assign pixel format configuration
    format.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    format.fmt.pix = state->format;
    format.fmt.pix.field = V4L2_FIELD_NONE;

    // Apply the format configuration to the video device
    if (ioctl(file_descriptor, VIDIOC_S_FMT, &format) < 0) {
      return Status::SetFormatError;
    }

    // Store the confirmed format configuration in the state structure
    state->format = format.fmt.pix;

    // Initialize the request buffer structure
    v4l2_requestbuffers buffers{};

    // Configure the number of buffers, memory type, and capture type
    buffers.count = state->buffer_count;
    buffers.memory = V4L2_MEMORY_MMAP;
    buffers.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;

    // Request buffers from the V4L2 device
    if (ioctl(file_descriptor, VIDIOC_REQBUFS, &buffers) < 0) {
      return Status::RequestBufferError;
    }

    // Store the actual buffer count assigned by the driver
    state->buffer_count = buffers.count;

    // Allocate memory for frame tracking if not already allocated
    if (!state->buffers) {
      // Allocate an array of FrameBuffer structures for each buffer
      state->buffers = new (std::nothrow) Struct::FrameBuffer[state->buffer_count];

      // Check allocation success
      if (!state->buffers) {
        return Status::InsufficientMemory;
      }
    }

    // Iterate through all buffers to map and queue them
    for (__u32 index = 0; index < buffers.count; ++index) {
      // Initialize V4L2 buffer descriptor
      v4l2_buffer buffer{};

      // Configure buffer index, memory type, and capture type
      buffer.index = index;
      buffer.memory = V4L2_MEMORY_MMAP;
      buffer.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;

      // Query buffer information from the device
      if (ioctl(file_descriptor, VIDIOC_QUERYBUF, &buffer) < 0) {
        // Release resources if querying fails
        dispose(frame, state);

        // Return appropriate error code
        return Status::QueryBufferError;
      }

      // Memory-map the buffer into user space
      state->buffers[index].data = static_cast<__u8 *>(
        mmap(
          nullptr,
          buffer.length,
          PROT_READ | PROT_WRITE,
          MAP_SHARED,
          file_descriptor,
          buffer.m.offset
        )
      );

      // Verify successful mapping
      if (state->buffers[index].data == MAP_FAILED) {
        // Reset buffer pointer to null
        state->buffers[index].data = nullptr;

        // Release allocated resources
        dispose(frame, state);

        // Return memory mapping error
        return Status::MemoryMapFailure;
      }

      // Store buffer size in frame metadata
      state->buffers[index].size = buffer.length;

      // Queue the buffer for video capture
      if (ioctl(file_descriptor, VIDIOC_QBUF, &buffer) < 0) {
        // Clean up in case of failure
        dispose(frame, state);

        // Return buffer queuing error
        return Status::QueueBufferError;
      }
    }

    // Calculate ARGB frame buffer size based on frame dimensions
    const __u32 argbFrameSize = state->format.width * state->format.height * 4;

    // Allocate memory for ARGB frame output buffer
    frame->argb.data = new (std::nothrow) __u8[argbFrameSize];

    // Validate ARGB buffer allocation
    if (!frame->argb.data) {
      // Release all allocated resources on failure
      dispose(frame, state);

      // Return insufficient memory status
      return Status::InsufficientMemory;
    }

    // Store ARGB frame buffer size
    frame->argb.size = argbFrameSize;

    // Initialization completed successfully
    return Status::Success;
  }

  /**
   * @brief Starts the video stream on the specified V4L2 camera device.
   *
   * This function enables the video capture stream by issuing the `VIDIOC_STREAMON`
   * ioctl command to the camera driver. It prepares the device to begin delivering
   * video frames to the pre-configured memory-mapped buffers established during
   * initialization. Upon successful execution, the streaming state is updated to
   * indicate that the camera is actively capturing frames.
   *
   * @param file_descriptor  The file descriptor representing the opened V4L2 camera device.
   * @param state            Pointer to the state structure that tracks the streaming status
   *                         and buffer configurations for the video device.
   *
   * @return Controller::Status:
   *         - Success: Video stream successfully started.
   *         - InvalidArgument: One or more input parameters are null or invalid.
   *         - StreamOnError: Failed to enable the video stream due to driver or hardware error.
   *
   * @note
   * - The `file_descriptor` must correspond to a properly initialized V4L2 device.
   * - The `state` structure must have been set up successfully using `init()`.
   * - This function only enables streaming; frame capture must be handled separately
   *   using the `captureFrame()` function.
   * - If streaming is already active, calling this function again may return a driver error.
   */
  Controller::Status Controller::startStream(
    const int file_descriptor,
    Struct::State* state
  ) {
    // Validate input arguments to ensure a valid file descriptor and state pointer
    if (file_descriptor < 0 || !state) {
      return Status::InvalidArgument;
    }

    // Specify the buffer type as video capture for streaming
    v4l2_buf_type buffer_type = V4L2_BUF_TYPE_VIDEO_CAPTURE;

    // Start the video stream using the V4L2 STREAMON ioctl command
    if (ioctl(file_descriptor, VIDIOC_STREAMON, &buffer_type) < 0) {
      return Status::StreamOnError;
    }

    // Update the state to indicate that streaming is now active
    state->streaming = true;

    // Return success status indicating that streaming started successfully
    return Status::Success;
  }

  /**
   * @brief Captures a single video frame from the active V4L2 stream and converts it to ARGB format.
   *
   * This function waits for a frame to become available from the camera device within the specified
   * timeout period. Once available, it dequeues the frame buffer, validates the data, and performs
   * color space conversion from the source pixel format to ARGB using the format controller. After
   * conversion, the buffer is re-queued back to the driver for reuse in future captures.
   *
   * @param file_descriptor  The file descriptor representing the opened V4L2 camera device.
   * @param frame            Pointer to a frame packet structure containing both raw and ARGB frame data.
   * @param state            Pointer to the current streaming state structure containing buffer mappings
   *                         and pixel format information.
   * @param timeout_ms       Timeout duration (in milliseconds) to wait for a frame before returning an error.
   *
   * @return Controller::Status:
   *         - Success: Frame successfully captured and converted to ARGB.
   *         - InvalidArgument: One or more parameters are null or invalid, or streaming is not active.
   *         - NoFrameAvailable: No frame was available within the specified timeout period.
   *         - DequeueBufferError: Failed to dequeue a buffer from the driver.
   *         - QueueBufferError: Failed to re-queue the buffer after processing.
   *         - UnexpectedDataError: Received invalid buffer index or corrupted data.
   *         - FormatConversionError: Failed to convert the raw frame to ARGB format.
   *
   * @note
   * - The `state` must represent an active and initialized stream (after `startStream()`).
   * - The `frame->argb` buffer must be pre-allocated and large enough to hold the ARGB frame.
   * - This function performs both frame retrieval and software color conversion.
   * - Always re-queues the buffer back to the driver to maintain continuous streaming.
   */
  Controller::Status Controller::captureFrame(
    const int file_descriptor,
    Struct::XCameraFrame* frame,
    const Struct::State* state,
    const int timeout_ms
  ) {
    // Validate input arguments
    if (file_descriptor < 0 || !frame || !state || !state->buffers || !state->streaming) {
      return Status::InvalidArgument;
    }

    // Create a file descriptor set to monitor the camera device
    fd_set file_descriptor_set;

    // Define the timeout period for waiting on frame availability
    timeval timeout{0, timeout_ms * 1000};

    // Initialize the result variable for the select() system call
    int select_result = 0;

    // Continuously attempt to wait for the camera device to be ready for reading.
    // This loop ensures that transient interruptions (such as signals causing EINTR)
    // do not prematurely terminate the waiting process.
    while (true) {
      // Initialize the descriptor set to empty before each select() call
      FD_ZERO(&file_descriptor_set);

      // Add the file descriptor for the camera device to the descriptor set
      FD_SET(file_descriptor, &file_descriptor_set);

      // Block until the camera device is ready for reading, or until the timeout expires.
      // select() monitors the file descriptor for readiness and returns:
      //   > 0 : the number of ready descriptors
      //   = 0 : timeout expired (no frame available)
      //   < 0 : an error occurred (check errno)
      select_result = select(
        file_descriptor + 1,
        &file_descriptor_set,
        nullptr,
        nullptr,
        &timeout
      );

      // Check if an error occurred during select()
      if (select_result < 0) {
        if (errno == EINTR) {
          // The select() call was interrupted by a signal (e.g., system interrupt).
          // This is a normal, recoverable condition — simply retry the select() call.
          continue;
        } else {
          // A genuine error occurred while waiting for data.
          // Return an UnexpectedDataError to indicate the capture process failed.
          return Status::UnexpectedDataError;
        }
      }

      // If select() succeeded (>= 0), exit the retry loop
      break;
    }

    // Return if no frame was available before the timeout expired
    if (select_result == 0) {
      return Status::NoFrameAvailable;
    }

    // Prepare a V4L2 buffer structure to dequeue a captured frame
    v4l2_buffer buffer{};

    // Configure the buffer type and memory mode for video capture
    buffer.memory = V4L2_MEMORY_MMAP;
    buffer.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;

    // Dequeue a filled buffer from the capture queue
    if (ioctl(file_descriptor, VIDIOC_DQBUF, &buffer) < 0) {
      return Status::DequeueBufferError;
    }

    // Ensure that the dequeued buffer index is within the valid range
    if (buffer.index >= state->buffer_count) {
      // Re-queue the invalid buffer to prevent buffer starvation
      ioctl(file_descriptor, VIDIOC_QBUF, &buffer);

      // Return error indicating unexpected data or corrupted state
      return Status::UnexpectedDataError;
    }

    // Assign the dequeued raw frame buffer to the frame packet for processing
    frame->raw.data = state->buffers[buffer.index].data;
    frame->raw.size = buffer.bytesused;

    // Convert the raw frame data to ARGB format using the format controller
    if (Format::Controller::convertFrameToARGB(frame, state->format) != Format::Controller::Status::Success) {
      // Re-queue the buffer if conversion fails
      ioctl(file_descriptor, VIDIOC_QBUF, &buffer);

      // Return format conversion error status
      return Status::FormatConversionError;
    }

    // Re-queue the processed buffer for reuse in future captures
    if (ioctl(file_descriptor, VIDIOC_QBUF, &buffer) < 0) {
      return Status::QueueBufferError;
    }

    // Return success after a frame has been successfully captured and processed
    return Status::Success;
  }

  /**
   * @brief Stops the active video streaming session on the V4L2 camera device.
   *
   * This function disables video capture by sending a `VIDIOC_STREAMOFF` ioctl command
   * to the V4L2 driver. It ensures that all queued buffers are returned to userspace
   * and marks the streaming state as inactive. This function should be called after
   * frame capture operations are complete to gracefully stop the video stream.
   *
   * @param file_descriptor  The file descriptor representing the opened V4L2 camera device.
   * @param state            Pointer to the current streaming state structure that tracks
   *                         the active streaming status and buffer management.
   *
   * @return Controller::Status:
   *         - Success: Streaming successfully stopped.
   *         - InvalidArgument: The file descriptor or state pointer is invalid.
   *         - StreamOffError: The `VIDIOC_STREAMOFF` ioctl command failed.
   *
   * @note
   * - Must be called only after a successful `startStream()` call.
   * - Once stopped, streaming cannot resume without reinitializing via `startStream()`.
   * - The streaming flag in the `state` structure is updated to reflect the stopped state.
   * - Does not unmap or release buffers; call `dispose()` for full cleanup.
   */
  Controller::Status Controller::stopStream(
    const int file_descriptor,
    Struct::State* state
  ) {
    // Validate input parameters to ensure a valid file descriptor and state pointer
    if (file_descriptor < 0 || !state) {
      return Status::InvalidArgument;
    }

    // Specify the buffer type as video capture for stream deactivation
    v4l2_buf_type buffer_type = V4L2_BUF_TYPE_VIDEO_CAPTURE;

    // Stop the video stream using the V4L2 STREAMOFF ioctl command
    if (ioctl(file_descriptor, VIDIOC_STREAMOFF, &buffer_type) < 0) {
      return Status::StreamOffError;
    }

    // Update the state to indicate that streaming has stopped
    state->streaming = false;

    // Return success status indicating that streaming stopped successfully
    return Status::Success;
  }

  /**
   * @brief Releases and cleans up all allocated frame buffers and streaming resources.
   *
   * This function performs a complete cleanup of memory and buffer mappings used
   * during streaming and frame capture. It unmaps all memory-mapped frame buffers,
   * deallocates ARGB conversion buffers, resets internal pointers, and restores
   * the streaming state to a clean, non-active condition. It should be called
   * when stopping the camera stream or before shutting down the application.
   *
   * @param frame         Pointer to the frame packet structure containing raw and ARGB
   *                      frame buffers to be released.
   * @param state         Pointer to the streaming state structure containing
   *                      memory-mapped frame buffers, pixel format, and streaming info.
   *
   * @note
   * - Safely handles null pointers; no operations are performed if arguments are invalid.
   * - Unmaps all memory-mapped buffers previously allocated via `mmap()`.
   * - Deletes dynamically allocated ARGB buffers in the frame packet.
   * - Resets all buffer sizes, pointers, and format data to default states.
   * - Should be called after `stopStream()` to ensure proper cleanup of all resources.
   */
  void Controller::dispose(
    Struct::XCameraFrame* frame,
    Struct::State* state
  ) {
    // Safely release resources associated with the frame packet if it exists
    if (frame) {
      // Reset raw frame buffer pointer and size (no deallocation since it's managed by V4L2)
      frame->raw.data = nullptr;
      frame->raw.size = 0;

      // Check if ARGB buffer exists before attempting to free it
      if (frame->argb.data) {
        // Free the dynamically allocated ARGB buffer memory
        delete[] frame->argb.data;

        // Nullify pointer to prevent dangling references
        frame->argb.data = nullptr;
      }

      // Reset ARGB frame size after releasing buffer
      frame->argb.size = 0;
    }

    // Safely release resources associated with the stream state if it exists
    if (state) {
      // Check if frame buffers were allocated and need to be unmapped
      if (state->buffers) {
        // Iterate through all mapped frame buffers and unmap them from memory
        for (__u32 index = 0; index < state->buffer_count; ++index) {
          if (state->buffers[index].data && state->buffers[index].data != MAP_FAILED) {
            munmap(state->buffers[index].data, state->buffers[index].size);
          }
        }

        // Free the dynamically allocated array of frame structures
        delete[] state->buffers;

        // Nullify the frames pointer to prevent accidental reuse
        state->buffers = nullptr;
      }

      // Reset buffer count and streaming state flags
      state->buffer_count = 0;
      state->streaming = false;

      // Clear the format structure to reset all configuration values
      std::memset(&state->format, 0, sizeof(state->format));
    }
  }
} // namespace XCamera::Stream

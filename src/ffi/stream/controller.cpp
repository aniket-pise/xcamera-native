// File Path: xcamera/src/ffi/stream/controller.cpp

#include "xcamera/xcamera.hpp"

// Expose C++ Stream Controller functions to C via `extern "C"` to ensure C linkage
extern "C" {
  /**
   * @brief Initializes the video streaming state and frame buffers.
   *
   * This function serves as a C-compatible wrapper for the C++ function
   * `XCamera::Stream::Controller::init()`. It configures the video capture
   * format, requests buffers from the V4L2 device, maps memory for frame
   * storage, and allocates an ARGB output buffer.
   *
   * @param file_descriptor  File descriptor of the opened V4L2 video device.
   * @param frame            Pointer to a XCameraFrame structure that stores
   *                         raw and ARGB frame buffers.
   * @param state            Pointer to the streaming state structure that
   *                         maintains buffer metadata and streaming status.
   *
   * @return 0 on success, non-zero on failure.
   *
   * @note This function must be called before starting the video stream.
   */
  int xcamera_stream_controller_init(
    const int file_descriptor,
    XCamera::Stream::Struct::XCameraFrame* frame,
    XCamera::Stream::Struct::State* state
  ) {
    // Call the C++ Stream Controller init() and return its status as an integer
    return static_cast<int>(
      XCamera::Stream::Controller::init(
        file_descriptor,
        frame,
        state
      )
    );
  }

  /**
   * @brief Starts the video streaming process for the given device.
   *
   * This function acts as a C wrapper around `XCamera::Stream::Controller::startStream()`.
   * It sends the `VIDIOC_STREAMON` ioctl command to the device to begin capturing
   * video frames.
   *
   * @param file_descriptor  File descriptor of the opened V4L2 video device.
   * @param state            Pointer to the streaming state structure.
   *
   * @return 0 on success, non-zero on failure.
   *
   * @note The `state` must have been properly initialized before calling this function.
   */
  int xcamera_stream_controller_start_stream(
    const int file_descriptor,
    XCamera::Stream::Struct::State* state
  ) {
    // Call the C++ Stream Controller startStream() and return its status as an integer
    return static_cast<int>(
      XCamera::Stream::Controller::startStream(
        file_descriptor,
        state
      )
    );
  }

  /**
   * @brief Captures a single video frame and converts it to ARGB format.
   *
   * This function wraps the C++ function `XCamera::Stream::Controller::captureFrame()`
   * to provide a C-compatible interface. It waits for frame availability within
   * a timeout, dequeues the buffer, performs format conversion to ARGB, and then
   * re-queues the buffer back to the capture device.
   *
   * @param file_descriptor  File descriptor of the opened V4L2 video device.
   * @param frame            Pointer to a XCameraFrame structure that stores
   *                         the captured raw and converted ARGB frame data.
   * @param state            Pointer to the current streaming state structure.
   * @param timeout_ms       Timeout duration in milliseconds for frame capture.
   *
   * @return 0 on success, non-zero on failure.
   *
   * @note This function should be called repeatedly to continuously capture frames.
   */
  int xcamera_stream_controller_capture_frame(
    const int file_descriptor,
    XCamera::Stream::Struct::XCameraFrame* frame,
    const XCamera::Stream::Struct::State* state,
    const int timeout_ms
  ) {
    // Call the C++ Stream Controller captureFrame() and return its status as an integer
    return static_cast<int>(
      XCamera::Stream::Controller::captureFrame(
        file_descriptor,
        frame,
        state,
        timeout_ms
      )
    );
  }

  /**
   * @brief Stops the ongoing video streaming process.
   *
   * This function is a C-compatible wrapper for
   * `XCamera::Stream::Controller::stopStream()`. It sends the
   * `VIDIOC_STREAMOFF` ioctl command to stop the device from capturing frames
   * and updates the streaming state.
   *
   * @param file_descriptor  File descriptor of the opened V4L2 video device.
   * @param state            Pointer to the streaming state structure.
   *
   * @return 0 on success, non-zero on failure.
   *
   * @note Always stop the stream before releasing resources or closing the device.
   */
  int xcamera_stream_controller_stop_stream(
    const int file_descriptor,
    XCamera::Stream::Struct::State* state
  ) {
    // Call the C++ Stream Controller stopStream() and return its status as an integer
    return static_cast<int>(
      XCamera::Stream::Controller::stopStream(
        file_descriptor,
        state
      )
    );
  }

  /**
   * @brief Releases allocated frame and state resources.
   *
   * This function provides a C-compatible wrapper for the C++ function
   * `XCamera::Stream::Controller::dispose()`. It safely frees allocated
   * memory for frame buffers, unmaps device memory, and resets the
   * streaming state.
   *
   * @param frame  Pointer to the XCameraFrame structure to be released.
   * @param state  Pointer to the streaming state structure to be cleaned up.
   *
   * @note This function should be called after stopping the stream
   *       to prevent memory leaks.
   */
  void xcamera_stream_controller_dispose(
    XCamera::Stream::Struct::XCameraFrame* frame,
    XCamera::Stream::Struct::State* state
  ) {
    // Call the C++ Stream Controller dispose() to release all allocated resources
    XCamera::Stream::Controller::dispose(
      frame,
      state
    );
  }
} // extern "C"

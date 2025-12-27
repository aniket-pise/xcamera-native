// File Path: xcamera/include/xcamera/xcamera.hpp

#pragma once

#ifndef XCAMERA_XCAMERA_HPP
#define XCAMERA_XCAMERA_HPP

#include <algorithm>
#include <asm-generic/int-ll64.h>
#include <cerrno>
#include <climits>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <libudev.h>
#include <libyuv/convert.h>
#include <linux/videodev2.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <vector>

#include "xcamera/internal/device/controller.hpp"
#include "xcamera/internal/device/enumerator.hpp"
#include "xcamera/internal/device/struct/device.hpp"

#include "xcamera/internal/format/controller.hpp"
#include "xcamera/internal/format/enumerator.hpp"

#include "xcamera/internal/stream/controller.hpp"
#include "xcamera/internal/stream/struct/frame_buffer.hpp"
#include "xcamera/internal/stream/struct/state.hpp"
#include "xcamera/internal/stream/struct/xcamera_frame.hpp"

/**
 * @brief Root namespace for the XCamera video capture and processing framework
 *
 * The XCamera namespace provides a comprehensive C++ interface for V4L2-compatible
 * video devices, offering device discovery, format enumeration, and streaming
 * capabilities through a modular and type-safe architecture.
 */
namespace XCamera {
  /**
   * @brief Device management namespace handling video device operations
   *
   * Provides functionality for device enumeration, opening/closing devices,
   * and querying device capabilities through the V4L2 (Video4Linux2) API.
   */
  namespace Device {
    /**
     * @brief Controller for basic V4L2 device operations
     *
     * Handles device node opening/closing and capability queries using
     * standard V4L2 ioctl commands in a thread-safe manner.
     */
    class Controller;

    /**
     * @brief Enumerator for discovering available video devices
     *
     * Scans the system for V4L2-compatible video devices using udev,
     * providing a list of available devices with their properties.
     */
    class Enumerator;

    /**
     * @brief Structures namespace for device-related data types
     *
     * Contains plain data structures used for device information representation
     * and transport between different components of the framework.
     */
    namespace Struct {
      /**
       * @brief Represents a detected video device in the system
       *
       * Stores essential device information including device node path,
       * system index, and initialization status for device management.
       */
      struct Device;
    } // namespace XCamera::Device::Struct
  } // namespace XCamera::Device

  /**
   * @brief Format management namespace for video format operations
   *
   * Handles pixel format enumeration, frame size discovery, and frame rate
   * querying for V4L2 devices, along with format conversion capabilities.
   */
  namespace Format {
    /**
     * @brief Controller for pixel format conversion operations
     *
     * Provides software-based conversion between various pixel formats
     * and ARGB representation using optimized libyuv routines.
     */
    class Controller;

    /**
     * @brief Enumerator for video format discovery
     *
     * Queries and enumerates supported pixel formats, frame sizes, and
     * frame intervals (framerates) available on V4L2 video devices.
     */
    class Enumerator;
  } // namespace XCamera::Format

  /**
   * @brief Video streaming namespace for frame capture operations
   *
   * Manages the complete video streaming pipeline including buffer allocation,
   * stream control, frame capture, and resource management for continuous
   * video acquisition.
   */
  namespace Stream {
    /**
     * @brief Controller for video streaming lifecycle management
     *
     * Handles stream initialization, start/stop operations, frame capture,
     * and resource cleanup for V4L2 video streaming sessions.
     */
    class Controller;

    /**
     * @brief Structures namespace for streaming-related data types
     *
     * Contains data structures for frame buffers, streaming state, and
     * complete frame representations used throughout the streaming pipeline.
     */
    namespace Struct {
      /**
       * @brief Represents a single frame buffer with data and size
       *
       * Lightweight container for raw video frame data captured from
       * the streaming source, used for frame transport and processing.
       */
      struct FrameBuffer;

      /**
       * @brief Maintains current streaming session state and configuration
       *
       * Tracks active buffers, frame format, and streaming status for
       * managing the video capture session lifecycle.
       */
      struct State;

      /**
       * @brief Comprehensive frame representation with raw and converted data
       *
       * Encapsulates both the original captured frame and its ARGB-converted
       * version, simplifying frame management in processing pipelines.
       */
      struct XCameraFrame;
    } // namespace XCamera::Stream::Struct
  } // namespace XCamera::Stream
} // namespace XCamera

#endif //XCAMERA_XCAMERA_HPP

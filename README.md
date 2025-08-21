# Video Streaming Application

This is a Qt-based video streaming application that uses OpenCV and GStreamer to display video streams.

## Prerequisites

Ensure the following dependencies are installed on your system:

- Qt5 (Core, Widgets)
- OpenCV with GStreamer support
- GStreamer and its plugins:
  ```bash
  sudo apt install libgstreamer1.0-dev gstreamer1.0-plugins-base gstreamer1.0-plugins-good gstreamer1.0-plugins-bad gstreamer1.0-plugins-ugly


  rtspsrc location="rtsp://localhost:8554/video1" latency=100 ! rtph264depay ! decodebin ! videoconvert ! video/x-raw, format=RGB ! appsink name="app_sink"


rm -rf build && mkdir build && cd build && cmake .. && make
./video_app "rtspsrc location=\"rtsp://localhost:8554/video1\" latency=100 ! rtph264depay ! decodebin ! videoconvert ! video/x-raw, format=RGB ! appsink name=\"app_sink\""

./video_app "rtspsrc location=rtsp://localhost:8554/video1 latency=100 ! rtph264depay ! v4l2h264dec ! imxvideoconvert_g2d ! video/x-raw,format=RGB ! appsink name=app_sink"

sudo apt install qt6-base-dev qt6-base-dev-tools


# Video Streaming Application

This is a Qt6-based video streaming application that uses GStreamer to display video streams with hardware acceleration.

## Prerequisites

Ensure the following dependencies are installed on your system:

- Qt6 (Core, Widgets)
- GStreamer and its plugins:
  ```bash
  sudo apt install libgstreamer1.0-dev gstreamer1.0-plugins-base gstreamer1.0-plugins-good gstreamer1.0-plugins-bad gstreamer1.0-plugins-ugly
  sudo apt install gstreamer1.0-imx
  qmake --version
  
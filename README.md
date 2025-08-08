# VideoPlayer Project

## Overview
The VideoPlayer project is a Qt-based application that utilizes GStreamer for video playback. It provides a user-friendly interface for playing video files within a Qt window.

## Project Structure
```
VideoPlayer
├── src
│   ├── main.cpp
│   ├── mainwindow.cpp
│   ├── gstreamerwidget.cpp
│   └── gstreamerwidget.h
├── headers
│   ├── mainwindow.h
│   └── gstreamerwidget.h
├── forms
│   └── mainwindow.ui
├── VideoPlayer.pro
└── README.md
```

## Files Description
- **src/main.cpp**: Entry point of the application. Initializes the Qt application and creates an instance of the MainWindow class.
- **src/mainwindow.cpp**: Implements the MainWindow class, setting up the main user interface and integrating the GStreamer widget.
- **src/gstreamerwidget.cpp**: Implements the GStreamerWidget class, handling the GStreamer pipeline and rendering video output within the Qt window.
- **src/gstreamerwidget.h**: Header file for the GStreamerWidget class, including methods for initializing the GStreamer pipeline and controlling playback.
- **headers/mainwindow.h**: Header file for the MainWindow class, including methods for setting up the UI and managing the GStreamer widget.
- **headers/gstreamerwidget.h**: Header file for the GStreamerWidget class, including properties for the GStreamer pipeline and methods for controlling playback.
- **forms/mainwindow.ui**: Qt Designer UI file defining the layout and components of the main window.
- **VideoPlayer.pro**: Project file for the Qt application, specifying configuration, sources, headers, and libraries required for building the project.

## Setup Instructions
1. Ensure you have Qt and GStreamer installed on your system.
2. Clone the repository or download the project files.
3. Open the project in Qt Creator.
4. Build the project using the provided `.pro` file.
5. Run the application to start using the VideoPlayer.

## Usage Guidelines
- Use the interface to load and play video files.
- Control playback using the provided buttons in the UI.
- Ensure that the necessary GStreamer plugins are installed for the video formats you wish to play.
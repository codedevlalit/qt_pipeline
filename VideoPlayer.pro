QT += core gui multimedia multimediawidgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = VideoPlayer
TEMPLATE = app

SOURCES += src/main.cpp \
           src/mainwindow.cpp \
           src/gstreamerwidget.cpp

HEADERS += headers/mainwindow.h \
           headers/gstreamerwidget.h

FORMS -= forms/mainwindow.ui

# Include GStreamer
INCLUDEPATH += headers \
               /usr/include/gstreamer-1.0 \
               /usr/include/glib-2.0 \
               /usr/lib/x86_64-linux-gnu/glib-2.0/include
               
LIBS += -lgstreamer-1.0 -lgobject-2.0 -lglib-2.0
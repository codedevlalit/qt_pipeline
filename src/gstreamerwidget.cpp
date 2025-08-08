#include <QPainter>
#include "gstreamerwidget.h"
#include <QVBoxLayout>
#include <QTimer>
#include <QDebug>
#include <gst/gst.h>
#include <gst/video/videooverlay.h>


GStreamerWidget::GStreamerWidget(QWidget *parent) : QWidget(parent), pipeline(nullptr) {
    QVBoxLayout *layout = new QVBoxLayout(this);
    setLayout(layout);
    // Initialize GStreamer
    gst_init(nullptr, nullptr);
}

GStreamerWidget::~GStreamerWidget() {
    stopPlayback();
}


void GStreamerWidget::initializePipeline(const QString &pipelineDescription) {
    stopPlayback(); // Stop any existing playback

    // Create the GStreamer pipeline
    pipeline = gst_parse_launch(pipelineDescription.toUtf8().constData(), nullptr);
    if (!pipeline) {
        qWarning() << "Failed to create GStreamer pipeline";
        return;
    }

    // Get the bus for the pipeline
    bus = gst_element_get_bus(pipeline);
}

void GStreamerWidget::startPlayback(const QString &uri) {
    stopPlayback(); // Stop any existing playback

    // Create the GStreamer pipeline
    QString pipelineStr = "videotestsrc ! videoconvert ! qt5videosink name=videosink";
    pipeline = gst_parse_launch(pipelineStr.toUtf8().constData(), nullptr);

    if (!pipeline) {
        qWarning() << "Failed to create GStreamer pipeline";
        return;
    }

    // Set the video sink to the widget
    GstElement *sink = gst_bin_get_by_name(GST_BIN(pipeline), "videosink");
    if (!sink) {
        qWarning() << "Failed to get videosink element";
        return;
    }

    // Set the widget property for qt5videosink
    g_object_set(sink, "widget", (guintptr)winId(), nullptr);

    // Set the window handle for the video sink
    WId winId = this->winId();
    g_object_set(sink, "widget", winId, nullptr);

    gst_object_unref(sink);

    // Start the pipeline
    gst_element_set_state(pipeline, GST_STATE_PLAYING);
}

void GStreamerWidget::stopPlayback() {
    if (pipeline) {
        gst_element_set_state(pipeline, GST_STATE_NULL);
        gst_object_unref(pipeline);
        pipeline = nullptr;
    }
}

void GStreamerWidget::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    painter.fillRect(rect(), Qt::black); // Fill the widget with a black background
}
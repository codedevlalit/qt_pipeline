#ifndef GSTREAMERWIDGET_H
#define GSTREAMERWIDGET_H

#include <QWidget>
#include <gst/gst.h>

class GStreamerWidget : public QWidget {
    Q_OBJECT

public:
    explicit GStreamerWidget(QWidget *parent = nullptr);
    ~GStreamerWidget();

    void initializePipeline(const QString &pipelineDescription);
    void startPlayback(const QString &uri);
    void stopPlayback();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    GstElement *pipeline;
    GstBus *bus;
    bool isPlaying;
};

#endif // GSTREAMERWIDGET_H
#include <QApplication>
#include <QLabel>
#include <QMainWindow>
#include <QImage>
#include <QPixmap>
#include <QDebug>
#include <QGridLayout>
#include <QWidget>
#include <gst/gst.h>
#include <gst/app/gstappsink.h>
#include <thread>
#include <vector>

class VideoWidget : public QLabel {
    Q_OBJECT

public:
    VideoWidget(const QString &pipeline, QWidget *parent = nullptr)
        : QLabel(parent), pipelineStr(pipeline) {
        setAlignment(Qt::AlignCenter);
        setText("Loading...");
        startStream();
    }

    ~VideoWidget() {
        stopStream();
    }

signals:
    void frameReady(const QImage &frame);
    void errorOccurred(const QString &error);

private:
    QString pipelineStr;
    GstElement *pipeline = nullptr;
    std::thread streamThread;
    bool running = false;

    void startStream() {
        running = true;
        streamThread = std::thread([this]() {
            gst_init(nullptr, nullptr);

            // Create the GStreamer pipeline
            pipeline = gst_parse_launch(pipelineStr.toStdString().c_str(), nullptr);
            if (!pipeline) {
                emit errorOccurred("Failed to create GStreamer pipeline");
                return;
            }

            // Set the pipeline to the playing state
            GstStateChangeReturn ret = gst_element_set_state(pipeline, GST_STATE_PLAYING);
            if (ret == GST_STATE_CHANGE_FAILURE) {
                emit errorOccurred("Failed to set pipeline to PLAYING state");
                gst_object_unref(pipeline);
                pipeline = nullptr;
                return;
            }

            // Get the appsink element
            GstElement *appsink = gst_bin_get_by_name(GST_BIN(pipeline), "app_sink");
            if (!appsink) {
                emit errorOccurred("Failed to get appsink element");
                gst_element_set_state(pipeline, GST_STATE_NULL);
                gst_object_unref(pipeline);
                pipeline = nullptr;
                return;
            }

            // Main loop to pull frames from the appsink
            while (running) {
                GstSample *sample = nullptr;
                g_signal_emit_by_name(appsink, "pull-sample", &sample);
                if (sample) {
                    GstBuffer *buffer = gst_sample_get_buffer(sample);
                    GstCaps *caps = gst_sample_get_caps(sample);
                    GstStructure *s = gst_caps_get_structure(caps, 0);

                    int width, height;
                    gst_structure_get_int(s, "width", &width);
                    gst_structure_get_int(s, "height", &height);

                    GstMapInfo map;
                    gst_buffer_map(buffer, &map, GST_MAP_READ);

                    // Handle RGBA8888 and BGRA8888 formats
                    QImage::Format imageFormat = QImage::Format_Invalid;
                    const gchar *format = gst_structure_get_string(s, "format");
                    if (g_strcmp0(format, "RGBA") == 0) {
                        imageFormat = QImage::Format_RGBA8888;
                    } else if (g_strcmp0(format, "BGRA") == 0) {
                        imageFormat = QImage::Format_ARGB32;
                    } else if (g_strcmp0(format, "RGB") == 0) {
                        imageFormat = QImage::Format_RGB888;
                    } else {
                        emit errorOccurred("Unsupported pixel format");
                        gst_buffer_unmap(buffer, &map);
                        gst_sample_unref(sample);
                        break;
                    }

                    QImage image(map.data, width, height, QImage::Format(imageFormat));
                    emit frameReady(image.copy());

                    gst_buffer_unmap(buffer, &map);
                    gst_sample_unref(sample);
                } else {
                    emit errorOccurred("Failed to pull sample from appsink");
                    break;
                }
            }

            // Cleanup
            gst_element_set_state(pipeline, GST_STATE_NULL);
            gst_object_unref(appsink);
            gst_object_unref(pipeline);
            pipeline = nullptr;
        });
    }

    void stopStream() {
        running = false;
        if (streamThread.joinable()) {
            streamThread.join();
        }
    }
};

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(const std::vector<QString> &pipelines, QWidget *parent = nullptr)
        : QMainWindow(parent) {
        auto *centralWidget = new QWidget(this);
        auto *layout = new QGridLayout(centralWidget);

        int rows = 3; // Number of rows in the grid
        int cols = 3; // Number of columns in the grid
        int index = 0;

        for (int row = 0; row < rows; ++row) {
            for (int col = 0; col < cols; ++col) {
                if (index < pipelines.size()) {
                    auto *widget = new VideoWidget(pipelines[index], this);
                    layout->addWidget(widget, row, col);

                    connect(widget, &VideoWidget::frameReady, this, [widget](const QImage &frame) {
                        widget->setPixmap(QPixmap::fromImage(frame).scaled(widget->size(), Qt::KeepAspectRatio));
                    });

                    connect(widget, &VideoWidget::errorOccurred, this, [](const QString &error) {
                        qDebug() << "Error:" << error;
                    });

                    ++index;
                }
            }
        }

        setCentralWidget(centralWidget);
    }
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    if (argc < 2) {
        qDebug() << "Usage: ./video_app <GStreamer pipeline 1> <GStreamer pipeline 2> ...";
        return -1;
    }

    std::vector<QString> pipelines;
    for (int i = 1; i < argc; ++i) {
        pipelines.emplace_back(argv[i]);
    }

    MainWindow window(pipelines);
    window.resize(800, 600);
    window.show();

    return app.exec();
}

#include "main.moc"
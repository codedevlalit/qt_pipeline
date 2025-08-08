#include "mainwindow.h"
#include "gstreamerwidget.h"
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // Set up the main layout
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(centralWidget);

    // Create and configure the GStreamer widget
    GStreamerWidget *gstreamerWidget = new GStreamerWidget(this);
    layout->addWidget(gstreamerWidget);

    // Set the central widget
    setCentralWidget(centralWidget);

    // Initialize the GStreamer pipeline with a sample pipeline description
    gstreamerWidget->initializePipeline("videotestsrc ! autovideosink");
}

MainWindow::~MainWindow()
{
}
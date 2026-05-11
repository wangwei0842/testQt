#include "mainwindow.h"

#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>

#include <QAction>
#include <QByteArray>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QKeySequence>
#include <QLabel>
#include <QMessageBox>
#include <QPalette>
#include <QPixmap>
#include <QResizeEvent>
#include <QScrollArea>
#include <QSize>
#include <QSizePolicy>
#include <QStatusBar>
#include <QToolBar>
#include <QtGlobal>

#include <vector>

namespace
{
constexpr double kMinScale = 0.05;
constexpr double kMaxScale = 16.0;
constexpr double kZoomStep = 1.25;
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , scrollArea_(new QScrollArea(this))
    , imageLabel_(new QLabel)
    , statusLabel_(new QLabel(this))
    , openAction_(nullptr)
    , zoomInAction_(nullptr)
    , zoomOutAction_(nullptr)
    , actualSizeAction_(nullptr)
    , fitToWindowAction_(nullptr)
    , scaleFactor_(1.0)
    , fitToWindow_(true)
{
    setWindowTitle(tr("Qt Image Viewer"));

    imageLabel_->setAlignment(Qt::AlignCenter);
    imageLabel_->setBackgroundRole(QPalette::Base);
    imageLabel_->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    imageLabel_->setText(tr("Open an image to start."));

    scrollArea_->setAlignment(Qt::AlignCenter);
    scrollArea_->setBackgroundRole(QPalette::Dark);
    scrollArea_->setWidget(imageLabel_);
    scrollArea_->setWidgetResizable(false);
    setCentralWidget(scrollArea_);

    statusLabel_->setText(tr("No image"));
    statusBar()->addPermanentWidget(statusLabel_);

    createActions();
    updateActions();
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);

    if (fitToWindow_ && !originalImage_.isNull()) {
        updateDisplayedImage();
    }
}

void MainWindow::openImage()
{
    const QString filePath = QFileDialog::getOpenFileName(
        this,
        tr("Open Image"),
        currentFilePath_.isEmpty() ? QString() : QFileInfo(currentFilePath_).absolutePath(),
        tr("Images (*.bmp *.dib *.jpeg *.jpg *.jpe *.jp2 *.png *.webp *.pbm *.pgm *.ppm *.pxm *.pnm *.tif *.tiff);;All Files (*)"));

    if (filePath.isEmpty()) {
        return;
    }

    QString errorMessage;
    const cv::Mat mat = loadImage(filePath, &errorMessage);
    if (mat.empty()) {
        QMessageBox::warning(this, tr("Open Image"), errorMessage);
        return;
    }

    const QImage image = matToImage(mat);
    if (image.isNull()) {
        QMessageBox::warning(this, tr("Open Image"), tr("Unsupported image color format."));
        return;
    }

    setImage(image, filePath);
}

void MainWindow::zoomIn()
{
    fitToWindow_ = false;
    fitToWindowAction_->setChecked(false);
    scaleFactor_ = boundedScale(scaleFactor_ * kZoomStep);
    updateDisplayedImage();
}

void MainWindow::zoomOut()
{
    fitToWindow_ = false;
    fitToWindowAction_->setChecked(false);
    scaleFactor_ = boundedScale(scaleFactor_ / kZoomStep);
    updateDisplayedImage();
}

void MainWindow::actualSize()
{
    fitToWindow_ = false;
    fitToWindowAction_->setChecked(false);
    scaleFactor_ = 1.0;
    updateDisplayedImage();
}

void MainWindow::toggleFitToWindow(bool checked)
{
    fitToWindow_ = checked;
    updateDisplayedImage();
}

cv::Mat MainWindow::loadImage(const QString &filePath, QString *errorMessage) const
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        if (errorMessage != nullptr) {
            *errorMessage = tr("Unable to open file.");
        }
        return cv::Mat();
    }

    const QByteArray bytes = file.readAll();
    if (bytes.isEmpty()) {
        if (errorMessage != nullptr) {
            *errorMessage = tr("The selected file is empty.");
        }
        return cv::Mat();
    }

    const auto *begin = reinterpret_cast<const uchar *>(bytes.constData());
    const std::vector<uchar> buffer(begin, begin + bytes.size());
    cv::Mat decoded = cv::imdecode(buffer, cv::IMREAD_UNCHANGED);
    if (decoded.empty() && errorMessage != nullptr) {
        *errorMessage = tr("Unsupported image format or damaged file.");
    }

    return decoded;
}

QImage MainWindow::matToImage(const cv::Mat &mat) const
{
    if (mat.empty()) {
        return QImage();
    }

    cv::Mat displayMat;
    if (mat.depth() == CV_8U) {
        displayMat = mat;
    } else {
        double minValue = 0.0;
        double maxValue = 0.0;
        cv::minMaxLoc(mat.reshape(1), &minValue, &maxValue);
        if (maxValue > minValue) {
            mat.convertTo(displayMat, CV_8U, 255.0 / (maxValue - minValue), -minValue * 255.0 / (maxValue - minValue));
        } else {
            mat.convertTo(displayMat, CV_8U);
        }
    }

    switch (displayMat.channels()) {
    case 1: {
        const QImage image(displayMat.data,
                           displayMat.cols,
                           displayMat.rows,
                           static_cast<int>(displayMat.step),
                           QImage::Format_Grayscale8);
        return image.copy();
    }
    case 3: {
        cv::Mat rgb;
        cv::cvtColor(displayMat, rgb, cv::COLOR_BGR2RGB);
        const QImage image(rgb.data,
                           rgb.cols,
                           rgb.rows,
                           static_cast<int>(rgb.step),
                           QImage::Format_RGB888);
        return image.copy();
    }
    case 4: {
        cv::Mat rgba;
        cv::cvtColor(displayMat, rgba, cv::COLOR_BGRA2RGBA);
        const QImage image(rgba.data,
                           rgba.cols,
                           rgba.rows,
                           static_cast<int>(rgba.step),
                           QImage::Format_RGBA8888);
        return image.copy();
    }
    default:
        break;
    }

    return QImage();
}

void MainWindow::createActions()
{
    QToolBar *toolBar = addToolBar(tr("Main"));
    toolBar->setMovable(false);

    openAction_ = toolBar->addAction(tr("Open"), this, &MainWindow::openImage);
    openAction_->setShortcut(QKeySequence::Open);

    toolBar->addSeparator();

    zoomInAction_ = toolBar->addAction(tr("Zoom In"), this, &MainWindow::zoomIn);
    zoomInAction_->setShortcut(QKeySequence::ZoomIn);

    zoomOutAction_ = toolBar->addAction(tr("Zoom Out"), this, &MainWindow::zoomOut);
    zoomOutAction_->setShortcut(QKeySequence::ZoomOut);

    actualSizeAction_ = toolBar->addAction(tr("Actual Size"), this, &MainWindow::actualSize);

    fitToWindowAction_ = toolBar->addAction(tr("Fit to Window"), this, &MainWindow::toggleFitToWindow);
    fitToWindowAction_->setCheckable(true);
    fitToWindowAction_->setChecked(fitToWindow_);
}

void MainWindow::setImage(const QImage &image, const QString &filePath)
{
    originalImage_ = image;
    currentFilePath_ = filePath;
    scaleFactor_ = 1.0;
    fitToWindow_ = true;
    fitToWindowAction_->setChecked(true);

    setWindowTitle(QStringLiteral("%1 - Qt Image Viewer").arg(QFileInfo(filePath).fileName()));
    updateDisplayedImage();
    updateActions();
}

void MainWindow::updateDisplayedImage()
{
    if (originalImage_.isNull()) {
        imageLabel_->setPixmap(QPixmap());
        imageLabel_->setText(tr("Open an image to start."));
        imageLabel_->adjustSize();
        statusLabel_->setText(tr("No image"));
        updateActions();
        return;
    }

    imageLabel_->setText(QString());

    double effectiveScale = scaleFactor_;
    if (fitToWindow_) {
        const QSize viewportSize = scrollArea_->viewport()->size();
        if (!viewportSize.isEmpty()) {
            const double widthScale = static_cast<double>(viewportSize.width()) / static_cast<double>(originalImage_.width());
            const double heightScale = static_cast<double>(viewportSize.height()) / static_cast<double>(originalImage_.height());
            effectiveScale = boundedScale(qMin(widthScale, heightScale));
        }
    }

    const QSize targetSize(qMax(1, qRound(originalImage_.width() * effectiveScale)),
                           qMax(1, qRound(originalImage_.height() * effectiveScale)));
    const QPixmap pixmap = QPixmap::fromImage(originalImage_).scaled(
        targetSize,
        Qt::KeepAspectRatio,
        Qt::SmoothTransformation);

    imageLabel_->setPixmap(pixmap);
    imageLabel_->resize(pixmap.size());

    statusLabel_->setText(QStringLiteral("%1 x %2  %3%")
                              .arg(originalImage_.width())
                              .arg(originalImage_.height())
                              .arg(qRound(effectiveScale * 100.0)));

    updateActions();
}

void MainWindow::updateActions()
{
    const bool hasImage = !originalImage_.isNull();
    zoomInAction_->setEnabled(hasImage && (!fitToWindow_ || scaleFactor_ < kMaxScale));
    zoomOutAction_->setEnabled(hasImage && (!fitToWindow_ || scaleFactor_ > kMinScale));
    actualSizeAction_->setEnabled(hasImage);
    fitToWindowAction_->setEnabled(hasImage);
}

double MainWindow::boundedScale(double scale) const
{
    return qBound(kMinScale, scale, kMaxScale);
}

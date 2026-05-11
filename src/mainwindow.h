#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QImage>
#include <QMainWindow>
#include <QString>

#include <opencv2/core.hpp>

class QAction;
class QLabel;
class QResizeEvent;
class QScrollArea;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

protected:
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void openImage();
    void zoomIn();
    void zoomOut();
    void actualSize();
    void toggleFitToWindow(bool checked);

private:
    cv::Mat loadImage(const QString &filePath, QString *errorMessage) const;
    QImage matToImage(const cv::Mat &mat) const;
    void createActions();
    void setImage(const QImage &image, const QString &filePath);
    void updateDisplayedImage();
    void updateActions();
    double boundedScale(double scale) const;

    QScrollArea *scrollArea_;
    QLabel *imageLabel_;
    QLabel *statusLabel_;

    QAction *openAction_;
    QAction *zoomInAction_;
    QAction *zoomOutAction_;
    QAction *actualSizeAction_;
    QAction *fitToWindowAction_;

    QImage originalImage_;
    QString currentFilePath_;
    double scaleFactor_;
    bool fitToWindow_;
};

#endif // MAINWINDOW_H

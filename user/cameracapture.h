#ifndef CAMERACAPTURE_H
#define CAMERACAPTURE_H

#pragma once
#include <QWidget>
#include <QTimer>
#include <QString>
#include <opencv2/opencv.hpp>

namespace Ui {
class CameraCapture;
}

class CameraCapture : public QWidget
{
    Q_OBJECT

public:
    explicit CameraCapture(QWidget *parent = nullptr);
    ~CameraCapture();

    // 사진 저장 경로 반환
    QString capturedImagePath() const { return m_imagePath; }

signals:
    void photoCaptured(const QString &imagePath); // 사진 촬영 완료 시 시그널

private slots:
    void onCaptureClicked();
    void updateFrame();

private:
    Ui::CameraCapture *ui;
    cv::VideoCapture m_cap;
    QTimer *m_timer;
    cv::Mat m_frame;
    QString m_imagePath;
};

#endif // CAMERACAPTURE_H

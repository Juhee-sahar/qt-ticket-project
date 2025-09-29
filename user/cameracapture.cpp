#include "cameracapture.h"
#include "ui_cameracapture.h"
#include <QMessageBox>
#include <QDir>
#include <QDateTime>
#include <QImage>
#include <QPixmap>

CameraCapture::CameraCapture(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::CameraCapture)
    , m_timer(new QTimer(this))
{
    ui->setupUi(this);

    // 카메라 열기
    m_cap.open(2);
    if (!m_cap.isOpened())
    {
        QMessageBox::critical(this, "카메라 오류", "카메라를 열 수 없습니다.");
        return;
    }

    // 타이머로 프레임 업데이트
    connect(m_timer, &QTimer::timeout, this, &CameraCapture::updateFrame);
    m_timer->start(30); // 약 30fps

    connect(ui->captureBtn, &QPushButton::clicked, this, &CameraCapture::onCaptureClicked);
}

CameraCapture::~CameraCapture()
{
    m_timer->stop();
    if (m_cap.isOpened())
        m_cap.release();
    delete ui;
}

void CameraCapture::updateFrame()
{
    m_cap >> m_frame;
    if (m_frame.empty())
        return;

    cv::Mat rgbFrame;
    cv::cvtColor(m_frame, rgbFrame, cv::COLOR_BGR2RGB);

    QImage qimg((uchar*)rgbFrame.data, rgbFrame.cols, rgbFrame.rows,
                rgbFrame.step, QImage::Format_RGB888);
    ui->cameraLabel->setPixmap(QPixmap::fromImage(qimg).scaled(ui->cameraLabel->size(), Qt::KeepAspectRatio));
}

void CameraCapture::onCaptureClicked()
{
    if (m_frame.empty())
        return;

    QString dir = "/home/jui/qt_project/user/resource/userface/";
    QDir().mkpath(dir);

    // 파일명만 생성
    QString filename = QString("%1.jpg").arg(QDateTime::currentSecsSinceEpoch());

    // 실제 저장할 절대 경로
    QString fullPath = dir + filename;

    bool ok = cv::imwrite(fullPath.toStdString(), m_frame);
    qDebug() << "Saving photo to:" << fullPath << " result=" << ok;

    if (!ok)
    {
        QMessageBox::critical(this, "저장 실패", "사진 저장에 실패했습니다!");
        return;
    }

    // DB에 저장할 상대 경로만
    m_imagePath = "/resource/userface/" + filename;

    emit photoCaptured(m_imagePath);
    // QMessageBox::information(this, "촬영 완료", "사진이 저장되었습니다!");
    close(); // 팝업 닫기
}

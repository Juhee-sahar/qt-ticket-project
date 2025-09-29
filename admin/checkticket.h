#ifndef CHECKTICKET_H
#define CHECKTICKET_H

#include <QWidget>
#include <QTimer>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <opencv2/opencv.hpp>
#include <opencv2/objdetect.hpp>

namespace Ui {
class CheckTicket;
}

class CheckTicket : public QWidget
{
    Q_OBJECT

public:
    explicit CheckTicket(QWidget *parent = nullptr);
    ~CheckTicket();

    void reload();


private slots:
    void captureFrame();
    void on_okBtn_clicked();
    void on_noBtn_clicked();
    void on_cameraOnOffBtn_clicked();   // 카메라 On/Off 슬롯

private:
    Ui::CheckTicket *ui;

    QTimer *timer;
    cv::VideoCapture cap;
    cv::QRCodeDetector qrDecoder;

    qint64 currentTicketId;
    QString currentUserId;
    int currentPerformanceId;

    QString lastQRData;   // 마지막으로 인식된 QR 저장

    void startCamera();   // 카메라 켜기
    void stopCamera();    // 카메라 끄기
    void showTicketInfo(const QVariantMap &ticketData);
    void insertValidation(const QString &status, const QString &reason = "");
    void resetUI();
};

#endif // CHECKTICKET_H

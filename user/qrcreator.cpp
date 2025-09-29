#include "qrcreator.h"

#include <QDir>
#include <QDateTime>
#include <QFileInfo>
#include <opencv2/opencv.hpp>
#include <qrencode.h>

QString QRCreator::generateQR(const QString &qrText)
{
    // libqrencode로 QR 생성
    QRcode *qrcode = QRcode_encodeString(qrText.toUtf8().constData(),
                                         1, QR_ECLEVEL_L, QR_MODE_8, 1);
    if (!qrcode)
        return QString();

    // OpenCV Mat 생성 (QR 크기 × 확대 비율)
    int scale = 10; // 픽셀 크기 (조정 가능)
    int size = qrcode->width * scale;
    cv::Mat qrImage(size, size, CV_8UC3, cv::Scalar(255, 255, 255));

    // QR 데이터를 Mat에 그리기
    for (int y = 0; y < qrcode->width; y++) {
        for (int x = 0; x < qrcode->width; x++) {
            if (qrcode->data[y * qrcode->width + x] & 1) {
                cv::rectangle(qrImage,
                              cv::Point(x * scale, y * scale),
                              cv::Point((x + 1) * scale, (y + 1) * scale),
                              cv::Scalar(0, 0, 0), cv::FILLED);
            }
        }
    }

    QRcode_free(qrcode);

    // 저장 경로 지정
    QString dir = "/home/jui/qt_project/user/resource/qrcodes/";
    QDir().mkpath(dir);
    QString filename = QString("%1%2.png")
                           .arg(dir)
                           .arg(QDateTime::currentSecsSinceEpoch());
    cv::imwrite(filename.toStdString(), qrImage);

    // DB에는 상대 경로만 저장
    return "/resource/qrcodes/" + QFileInfo(filename).fileName();
}

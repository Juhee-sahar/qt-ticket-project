#ifndef QR_CREATOR_H
#define QR_CREATOR_H

#include <QString>

class QRCreator
{
public:
    // qrText를 QR 이미지로 저장하고, 저장된 경로를 반환
    static QString generateQR(const QString &qrText);
};

#endif // QR_CREATOR_H

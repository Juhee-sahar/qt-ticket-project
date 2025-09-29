#ifndef PAYMENT_H
#define PAYMENT_H

#include <QWidget>

#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QMessageBox>
#include <QDateTime>

#include <QDir>
#include <opencv2/opencv.hpp>

#include "sessionmanager.h"
#include "cameracapture.h"
#include "qrcreator.h"

namespace Ui {
class Payment;
}

class Payment : public QWidget
{
    Q_OBJECT

public:
    explicit Payment(QWidget *parent = nullptr);
    ~Payment();

signals:
    // void showCheckTicket(qint64 ticketId);
    void successPayment();

public slots :
    void loadPayment(int id);

private slots :
    void on_btnPayment_clicked();

private:
    Ui::Payment *ui;

    int perId = 0;
    int num = 0;

    // bool captureUserPhoto(QString &savePath); // 사진 캡처
};

#endif // PAYMENT_H

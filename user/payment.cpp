#include "payment.h"
#include "ui_payment.h"

Payment::Payment(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Payment)
{
    ui->setupUi(this);

    connect(ui->paymentBtn, &QPushButton::clicked, this, &Payment::on_btnPayment_clicked);
}

Payment::~Payment()
{
    delete ui;
}

void Payment::loadPayment(int id)
{
    perId = id;
    num = ui->numSpin->value();
}

void Payment::on_btnPayment_clicked()
{
    QString userId = SessionManager::instance().userId();
    if (userId.isEmpty())
    {
        QMessageBox::warning(this, "오류", "로그인 정보가 없습니다.");
        return;
    }

    if (perId <= 0)
    {
        QMessageBox::warning(this, "오류", "공연 정보가 없습니다.");
        return;
    }

    CameraCapture *cam = new CameraCapture(this); // Payment를 부모로 지정
    cam->setAttribute(Qt::WA_DeleteOnClose);      // 닫을 때 자동 삭제
    cam->show();

    // 사진 촬영 완료 시 DB insert 진행
    connect(cam, &CameraCapture::photoCaptured, this, [=](const QString &photoPath)
    {
        // 사용자 정보 조회
        QSqlQuery userQuery;
        userQuery.prepare("SELECT name, birthyear, gender FROM users WHERE user_id = :id");
        userQuery.bindValue(":id", userId);
        if (!userQuery.exec() || !userQuery.next())
        {
            QMessageBox::critical(this, "DB 오류", "사용자 정보를 가져올 수 없습니다.");
            return;
        }
        QString userName = userQuery.value("name").toString();
        int birthyear = userQuery.value("birthyear").toInt();
        QString gender = userQuery.value("gender").toString();

        // 공연 정보 조회
        QSqlQuery perQuery;
        perQuery.prepare("SELECT performance_id, name, event_datetime, location FROM performances WHERE performance_id = :id");
        perQuery.bindValue(":id", perId);
        if (!perQuery.exec() || !perQuery.next())
        {
            QMessageBox::critical(this, "DB 오류", "공연 정보를 불러올 수 없습니다.");
            return;
        }
        QString perName = perQuery.value("name").toString();
        QDateTime eventDate = perQuery.value("event_datetime").toDateTime();
        QString location = perQuery.value("location").toString();

        int num = ui->numSpin->value();
        qint64 lastTicketId = -1;

        for (int i = 0; i < num; i++)
        {
            QString seatNumber = QString("A%1").arg(i + 1);

            // QR 문자열 생성
            QString qrText = QString("%1_%2_%3_%4_%5_%6_%7_%8_%9")
                                 .arg(userId)
                                 .arg(userName)
                                 .arg(birthyear)
                                 .arg(gender)
                                 .arg(perId)
                                 .arg(perName)
                                 .arg(eventDate.toString("yyyy-MM-dd_HH:mm"))
                                 .arg(location)
                                 .arg(seatNumber);

            // QR 이미지 파일 생성 → 상대경로 리턴
            QString qrPath = QRCreator::generateQR(qrText);
            if (qrPath.isEmpty())
            {
                QMessageBox::critical(this, "QR 오류", "QR 코드 생성에 실패했습니다.");
                return;
            }

            // 티켓 DB insert
            QSqlQuery query;
            query.prepare(R"(INSERT INTO ticket_purchases
            (user_id, user_name, birthyear, gender, image_url, performance_id,
             performance_name, event_datetime, location, seat_number, qr_code)
            VALUES
            (:user_id, :user_name, :birthyear, :gender, :image_url, :performance_id,
             :performance_name, :event_datetime, :location, :seat_number, :qr_code)
            )");

            query.bindValue(":user_id", userId);
            query.bindValue(":user_name", userName);
            query.bindValue(":birthyear", birthyear);
            query.bindValue(":gender", gender);
            query.bindValue(":image_url", photoPath);
            query.bindValue(":performance_id", perId);
            query.bindValue(":performance_name", perName);
            query.bindValue(":event_datetime", eventDate);
            query.bindValue(":location", location);
            query.bindValue(":seat_number", seatNumber);
            query.bindValue(":qr_code", qrPath);   // ✅ QR 이미지 경로 저장

            if (!query.exec())
            {
                QMessageBox::critical(this, "결제 실패", "티켓 구매 중 오류가 발생했습니다.");
                qDebug() << query.lastError().text();
                return;
            }

            lastTicketId = query.lastInsertId().toLongLong();
        }

        if (lastTicketId > 0)
        {
            emit successPayment();
        }
    });
}

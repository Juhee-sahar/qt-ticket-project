#include "checkticket.h"
#include "ui_checkticket.h"

CheckTicket::CheckTicket(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::CheckTicket)
{
    ui->setupUi(this);

    // QLabel 초기화
    ui->qrLabel->clear();
    ui->imgLabel->clear();
    ui->nameLabel->clear();
    ui->dateLabel->clear();
    ui->placeLabel->clear();
    ui->siteLabel->clear();
}

CheckTicket::~CheckTicket()
{
    delete ui;
}

// 외부에서 호출하는 티켓 로드 함수
void CheckTicket::loadTicket(const QString &performanceName,
                             const QString &eventDate,
                             const QString &location,
                             const QString &userId)
{
    loadTicketFromDB(performanceName, eventDate, location, userId);
}

void CheckTicket::loadTicketFromDB(const QString &performanceName,
                                   const QString &eventDate,
                                   const QString &location,
                                   const QString &userId)
{
    QSqlDatabase db = DatabaseManager::getDatabase();
    if (!db.isOpen())
    {
        qDebug() << "DB 연결 실패!";
        return;
    }

    QString queryStr = R"(
        SELECT qr_code, performance_name, event_datetime, location, seat_number, image_url
        FROM ticket_purchases
        WHERE user_id = :userId
          AND performance_name = :performanceName
          AND DATE_FORMAT(event_datetime, '%Y-%m-%d %H:%i') = :eventDate
          AND location = :location
        LIMIT 1
    )";

    QSqlQuery query(db);
    query.prepare(queryStr);
    query.bindValue(":userId", userId);
    query.bindValue(":performanceName", performanceName);
    query.bindValue(":eventDate", eventDate);
    query.bindValue(":location", location);

    if (!query.exec())
    {
        qDebug() << "쿼리 실패:" << query.lastError().text();
        return;
    }

    if (query.next())
    {
        // DB에서 가져온 데이터
        QString qrPath = query.value("qr_code").toString();
        QString perfName = query.value("performance_name").toString();
        QString eventTime = query.value("event_datetime").toString();
        QString place = query.value("location").toString();
        QString seat = query.value("seat_number").toString();
        QString imgPath = query.value("image_url").toString();

        // QLabel에 표시
        ui->nameLabel->setText(perfName);
        ui->dateLabel->setText(eventTime);
        ui->placeLabel->setText(place);
        ui->siteLabel->setText(seat);

        // 절대 경로로 변환
        QString qrFullPath  = "/home/jui/qt_project/user" + qrPath;
        QString imgFullPath = "/home/jui/qt_project/user" + imgPath;

        // QR 이미지
        QPixmap qrPix(qrFullPath);
        if (qrPix.isNull())
        {
            qDebug() << "QR 이미지 로드 실패!" << qrFullPath;
        }
        else
        {
            ui->qrLabel->setPixmap(qrPix.scaled(ui->qrLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
        }

        // 사용자 이미지
        QPixmap userPix(imgFullPath);
        if (userPix.isNull())
        {
            qDebug() << "사용자 이미지 로드 실패!" << imgFullPath;
        }
        else
        {
            ui->imgLabel->setPixmap(userPix.scaled(ui->imgLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
        }
    }
    else
    {
        QMessageBox::warning(this, "티켓 없음", "해당 티켓 정보를 찾을 수 없습니다.");
    }
}

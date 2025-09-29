#include "checkticket.h"
#include "ui_checkticket.h"
#include "sessionmanager.h"

#include <QImage>
#include <QDebug>
#include <QDateTime>

CheckTicket::CheckTicket(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::CheckTicket)
    , currentTicketId(-1)
    , currentPerformanceId(-1)
{
    ui->setupUi(this);

    // 처음에는 카메라 꺼진 상태
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &CheckTicket::captureFrame);

    ui->infoLabel->setText("QR 코드를 스캔하려면 카메라를 켜세요.");
}

CheckTicket::~CheckTicket()
{
    stopCamera();
    delete ui;
}

void CheckTicket::startCamera()
{
    if (!cap.isOpened())
    {
        cap.open(2);
        if (!cap.isOpened())
        {
            QMessageBox::critical(this, "카메라 오류", "카메라를 열 수 없습니다.");
            return;
        }
    }
    timer->start(30);
    ui->cameraOnOffBtn->setText("카메라 끄기");
}

void CheckTicket::stopCamera()
{
    if (timer->isActive())
        timer->stop();
    if (cap.isOpened())
        cap.release();

    ui->cameraLabel->clear();
    ui->cameraOnOffBtn->setText("카메라 켜기");
}

void CheckTicket::on_cameraOnOffBtn_clicked()
{
    if (timer->isActive())
        stopCamera();
    else
        startCamera();
}

void CheckTicket::captureFrame()
{
    cv::Mat frame;
    cap >> frame;
    if (frame.empty()) return;

    // QR 인식
    std::string data = qrDecoder.detectAndDecode(frame);
    if (!data.empty())
    {
        QString qrData = QString::fromStdString(data);

        // 같은 QR 반복 인식 방지
        if (qrData != lastQRData)
        {
            lastQRData = qrData;
            qDebug() << "QR 인식됨:" << qrData;

            QStringList parts = qrData.split("_");
            if (parts.size() >= 10)
            {
                QString userId = parts[0];
                int performanceId = parts[4].toInt();
                QString seat = parts[9];

                // DB 조회
                QSqlQuery query;
                query.prepare(R"(
                    SELECT * FROM ticket_purchases
                    WHERE user_id = :userId
                      AND performance_id = :performanceId
                      AND seat_number = :seat
                )");
                query.bindValue(":userId", userId);
                query.bindValue(":performanceId", performanceId);
                query.bindValue(":seat", seat);

                if (query.exec() && query.next())
                {
                    QVariantMap ticketData;
                    ticketData["ticket_id"] = query.value("ticket_id");
                    ticketData["user_id"] = query.value("user_id");
                    ticketData["user_name"] = query.value("user_name");
                    ticketData["performance_id"] = query.value("performance_id");
                    ticketData["performance_name"] = query.value("performance_name");
                    ticketData["event_datetime"] = query.value("event_datetime");
                    ticketData["location"] = query.value("location");
                    ticketData["seat_number"] = query.value("seat_number");

                    currentTicketId = ticketData["ticket_id"].toLongLong();
                    currentUserId = ticketData["user_id"].toString();
                    currentPerformanceId = ticketData["performance_id"].toInt();

                    showTicketInfo(ticketData);
                }
                else
                {
                    ui->infoLabel->setText("DB에 해당 티켓이 존재하지 않습니다.");
                }
            }
            else
            {
                ui->infoLabel->setText("잘못된 QR 코드입니다.");
            }
        }
    }

    // 카메라 화면 출력
    cv::cvtColor(frame, frame, cv::COLOR_BGR2RGB);
    QImage img(frame.data, frame.cols, frame.rows, frame.step, QImage::Format_RGB888);
    ui->cameraLabel->setPixmap(QPixmap::fromImage(img).scaled(ui->cameraLabel->size(), Qt::KeepAspectRatio));
}

void CheckTicket::showTicketInfo(const QVariantMap &ticketData)
{
    QString info = QString("티켓 ID: %1\n사용자: %2\n공연: %3\n일시: %4\n장소: %5\n좌석: %6")
                       .arg(ticketData["ticket_id"].toString())
                       .arg(ticketData["user_name"].toString())
                       .arg(ticketData["performance_name"].toString())
                       .arg(ticketData["event_datetime"].toDateTime().toString("yyyy-MM-dd HH:mm"))
                       .arg(ticketData["location"].toString())
                       .arg(ticketData["seat_number"].toString());

    ui->infoLabel->setText(info);
}

void CheckTicket::insertValidation(const QString &status, const QString &reason)
{
    if (currentTicketId < 0 || currentUserId.isEmpty() || currentPerformanceId < 0)
    {
        QMessageBox::warning(this, "오류", "검증할 티켓 정보가 없습니다.");
        return;
    }

    QString adminId = SessionManager::instance().userId();
    if (adminId.isEmpty())
    {
        QMessageBox::warning(this, "세션 오류", "로그인된 관리자 정보가 없습니다.");
        return;
    }

    QSqlQuery query;
    query.prepare(R"(
        INSERT INTO ticket_validations (admin_id, user_id, performance_id, ticket_id, status, reason)
        VALUES (:admin_id, :user_id, :performance_id, :ticket_id, :status, :reason)
    )");
    query.bindValue(":admin_id", adminId);
    query.bindValue(":user_id", currentUserId);
    query.bindValue(":performance_id", currentPerformanceId);
    query.bindValue(":ticket_id", currentTicketId);
    query.bindValue(":status", status);
    query.bindValue(":reason", reason);

    if (!query.exec())
    {
        QMessageBox::critical(this, "DB 오류", query.lastError().text());
        return;
    }

    QMessageBox::information(this, "완료", QString("티켓 %1 처리 완료").arg(status));

    // 처리 후 화면 리셋
    resetUI();
}

void CheckTicket::resetUI()
{
    // 현재 상태 초기화
    currentTicketId = -1;
    currentUserId.clear();
    currentPerformanceId = -1;
    lastQRData.clear();

    // UI 초기화
    ui->infoLabel->setText("QR 코드를 스캔하려면 카메라를 켜세요.");
    ui->msgEdit->clear();
}

void CheckTicket::on_okBtn_clicked()
{
    insertValidation("승인");
    reload();
}

void CheckTicket::on_noBtn_clicked()
{
    QString reason = ui->msgEdit->text();
    if (reason.isEmpty())
    {
        QMessageBox::warning(this, "거부 사유 필요", "거부 사유를 입력하세요.");
        return;
    }
    insertValidation("거부", reason);
    reload();
}

void CheckTicket::reload()
{
    // 상태 초기화
    currentTicketId = -1;
    currentUserId.clear();
    currentPerformanceId = -1;
    lastQRData.clear();

    // 라벨/입력창 초기화
    ui->infoLabel->setText("QR 코드를 스캔하려면 카메라를 켜세요.");
    ui->msgEdit->clear();

    // 카메라가 켜져 있으면 초기화 후 다시 시작
    if (timer->isActive()) {
        stopCamera();
        startCamera();
    }
}

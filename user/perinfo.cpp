#include "perinfo.h"
#include "ui_perinfo.h"

PerInfo::PerInfo(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::PerInfo)
{
    ui->setupUi(this);

    connect(ui->buyBtn, &QPushButton::clicked, this, &PerInfo::on_btnPayment_clicked);
}

PerInfo::~PerInfo()
{
    delete ui;
}

void PerInfo::loadPerformance(const QString &name, const QString &date, const QString &place)
{
    QSqlQuery query;
    query.prepare(R"(
        SELECT performance_id, category, name,
               DATE_FORMAT(event_datetime, '%Y-%m-%d %H:%i') AS event_datetime,
               location, total_seats,
               price, rating, details, image_url
        FROM performances
        WHERE name = :name
          AND DATE_FORMAT(event_datetime, '%Y-%m-%d %H:%i') = :date
          AND location = :place
    )");

    query.bindValue(":name", name);
    query.bindValue(":date", date);
    query.bindValue(":place", place);

    if (!query.exec()) {
        qDebug() << "쿼리 실패:" << query.lastError().text();
        return;
    }

    if (query.next()) {
        // perId 저장
        perId = query.value("performance_id").toInt();

        // ui 텍스트
        ui->labelName->setText(query.value("name").toString());
        ui->labelDate->setText(query.value("event_datetime").toString());
        ui->labelPlace->setText(query.value("location").toString());
        ui->labelPrice->setText(QString::number(query.value("price").toInt()) + "원");
        // ui->labelRemain->setText(QString::number(query.value("remaining_seats").toInt()) + "석");
        ui->labelRating->setText(query.value("rating").toString());
        ui->textDetails->setPlainText(query.value("details").toString());

        QString dbPath = query.value("image_url").toString();
        // 예: "/resource/performance/이미지.png"

        // 프로젝트 루트 절대경로
        QString basePath = "/home/jui/qt_project/user";

        QString fullPath = basePath + dbPath;
        QPixmap pixmap;

        if (QFile::exists(fullPath)) {
            if (pixmap.load(fullPath)) {
                ui->labelImage->setPixmap(
                    pixmap.scaled(ui->labelImage->size(),
                                  Qt::KeepAspectRatio,
                                  Qt::SmoothTransformation)
                    );
            } else {
                qDebug() << "이미지 로드 실패:" << fullPath;
            }
        } else {
            qDebug() << "이미지 파일 없음:" << fullPath;
        }

    }
}

void PerInfo::on_btnPayment_clicked()
{
    if (perId > 0) {
        emit showPayment(perId);
    } else {
        QMessageBox::warning(this, "오류", "공연 정보가 없습니다.");
    }
}

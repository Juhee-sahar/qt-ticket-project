#include "addperfomance.h"
#include "ui_addperfomance.h"

AddPerfomance::AddPerfomance(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::AddPerfomance)
{
    ui->setupUi(this);

    // 공연 분류 카테고리 설정
    ui->comboBox->addItems({"콘서트", "뮤지컬", "연극", "클래식", "무용", "전시", "행사"});
    ui->comboBox->setCurrentText("콘서트");

    // 관람 등급 카테고리 설정
    ui->gradeCombo->addItems({"전체관람가", "7세 이상", "12세 이상", "15세 이상", "18세 이상"});
    ui->gradeCombo->setCurrentText("전체관람가");

    ui->dateEdit->setDate(QDate::currentDate());

    connect(ui->confirmBtn, &QPushButton::clicked, this, &AddPerfomance::onComfirmClicked);
    connect(ui->imgBtn, &QPushButton::clicked, this, &AddPerfomance::onImgBtnClicked);
}

AddPerfomance::~AddPerfomance()
{
    delete ui;
}

void AddPerfomance::onImgBtnClicked()
{

    // 원본 이미지 선택
    QString filePath = QFileDialog::getOpenFileName(
        this,
        "이미지 선택",
        QDir::homePath(),
        "Images (*.png *.jpg *.jpeg *.bmp)"
        );

    if (filePath.isEmpty())
        return;

    // QLabel에는 원본 경로 표시
    ui->imgUrlLabel->setText(filePath);

    // DB에 넣을 프로젝트 내부 경로
    QFileInfo fileInfo(filePath);
    QString fileName = fileInfo.fileName();
    QString dbPath = "/resource/performance/" + fileName; // DB에 저장할 경로
    m_imageDbPath = dbPath;  // 클래스 멤버에 저장

    // 실제 폴더에 복사
    QString saveDir = "/home/jui/qt_project/admin/resource/performance";
    QDir dir;
    if (!dir.exists(saveDir)) {
        if (!dir.mkpath(saveDir)) {
            QMessageBox::warning(this, "폴더 생성 실패", "이미지 저장 폴더를 생성할 수 없습니다.");
            return;
        }
    }

    QString savePath = saveDir + "/" + fileName;

    // 동일 파일명 존재 시 UUID 붙여서 덮어쓰기 방지
    if (QFile::exists(savePath)) {
        QString uuid = QUuid::createUuid().toString(QUuid::WithoutBraces);
        savePath = saveDir + "/" + uuid + "_" + fileName;
        m_imageDbPath = "/resource/performance/" + uuid + "_" + fileName;
    }

    if (!QFile::copy(filePath, savePath)) {
        QMessageBox::warning(this, "복사 실패", "이미지를 지정 폴더로 복사할 수 없습니다.");
        return;
    }
}

void AddPerfomance::onComfirmClicked()
{
    QString adminId = "";
    if (SessionManager::instance().isLoggedIn())
    {
        adminId = SessionManager::instance().userId();
    }

    // 입력값 가져오기
    QString category = ui->comboBox->currentText();
    QString name = ui->nameEdit->text().trimmed();
    QDateTime datetime = ui->dateEdit->dateTime();
    QString location = ui->placeEdit->text().trimmed();
    int totalSeats = ui->seatSpin->value();
    int price = ui->priceEdit->text().toInt();
    QString rating = ui->gradeCombo->currentText();
    QString details = ui->infoEdit->toPlainText().trimmed();
    QString createdBy = adminId;  // TODO: 로그인 사용자 ID로 대체 가능
    // QString imageUrl = ui->imgUrlLabel->text().trimmed(); // 선택된 이미지 경로

    if (name.isEmpty() || location.isEmpty()) {
        QMessageBox::warning(this, "입력 오류", "필수 입력 항목을 모두 입력하세요.");
        return;
    }

    // INSERT 실행
    if (insertPerformance(category, name, datetime, location,
                          totalSeats, price, rating, details, createdBy, m_imageDbPath)) {
        QMessageBox::information(this, "등록 완료", "공연이 성공적으로 등록되었습니다.");
        emit addSuccess();   // 성공 시 시그널 발생
        resetInputs();
    } else {
        QMessageBox::critical(this, "등록 실패", "공연 등록에 실패했습니다. 콘솔 로그를 확인하세요.");
    }
}

bool AddPerfomance::insertPerformance(const QString &category,
                               const QString &name,
                               const QDateTime &datetime,
                               const QString &location,
                               int totalSeats,
                               int price,
                               const QString &rating,
                               const QString &details,
                               const QString &createdBy,
                               const QString &imageUrl)
{
    QSqlDatabase db = DatabaseManager::getDatabase();
    if (!db.isOpen()) {
        qDebug() << "DB 연결 안됨!";
        return false;
    }

    QSqlQuery query(db);
    query.prepare(R"(
        INSERT INTO performances
        (category, name, event_datetime, location, total_seats,
         image_url, price, rating, details, created_by)
        VALUES
        (:category, :name, :event_datetime, :location, :total_seats,
         :image_url, :price, :rating, :details, :created_by)
    )");

    query.bindValue(":category", category);
    query.bindValue(":name", name);
    query.bindValue(":event_datetime", datetime.toString("yyyy-MM-dd HH:mm:ss"));
    query.bindValue(":location", location);
    query.bindValue(":total_seats", totalSeats);
    query.bindValue(":image_url", imageUrl);
    query.bindValue(":price", price);
    query.bindValue(":rating", rating);
    query.bindValue(":details", details);
    query.bindValue(":created_by", createdBy);

    if (!query.exec()) {
        qDebug() << "INSERT 실패:" << query.lastError().text();
        return false;
    }

    return true;
}

void AddPerfomance::resetInputs()
{
    ui->nameEdit->clear();
    ui->placeEdit->clear();
    ui->seatSpin->clear();
    ui->priceEdit->clear();
    ui->gradeCombo->setCurrentIndex(0);
    ui->infoEdit->clear();
    ui->imgUrlLabel->clear();
    ui->comboBox->setCurrentIndex(0);

    QDate today = QDate::currentDate();
    QTime midnight(0, 0, 0);  // 00:00:00
    QDateTime todayMidnight(today, midnight);

    ui->dateEdit->setDateTime(todayMidnight);

    m_imageDbPath.clear();
}

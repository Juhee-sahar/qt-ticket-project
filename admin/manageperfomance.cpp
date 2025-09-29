#include "manageperfomance.h"
#include "ui_manageperfomance.h"

ManagePerfomance::ManagePerfomance(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ManagePerfomance)
{
    ui->setupUi(this);

    // 콤보박스 기본 카테고리 설정
    ui->comboBox->addItems({"콘서트", "뮤지컬", "연극", "클래식", "무용", "전시", "행사"});
    ui->comboBox->setCurrentText("콘서트");

    // 테이블뷰 설정
    ui->tableView->setModel(m_model);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->horizontalHeader()->setStretchLastSection(true);


    connect(ui->addBtn, &QPushButton::clicked, this, &ManagePerfomance::showPerAdd);
    // connect(ui->editBtn, &QPushButton::clicked, this, &PerManage::editPerformance);
    // connect(ui->delBtn, &QPushButton::clicked, this, &PerManage::delPerformance);
    connect(ui->comboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &ManagePerfomance::onCategoryChanged);

    // 기본 카테고리 로드
    loadPerformances(ui->comboBox->currentText());
}

ManagePerfomance::~ManagePerfomance()
{
    delete ui;
}

void ManagePerfomance::loadPerformances(const QString &category)
{
    QSqlDatabase db = DatabaseManager::getDatabase();

    QString queryStr = R"(
        SELECT
            p.name AS '공연명',
            DATE_FORMAT(p.event_datetime, '%Y-%m-%d %H:%i') AS '일시',
            p.location AS '장소',
            p.total_seats AS '총 좌석수',
            IFNULL(COUNT(t.ticket_id), 0) AS '예약된 좌석 수',
            (p.total_seats - IFNULL(COUNT(t.ticket_id),0)) AS '남은 좌석 수',
            p.price AS '가격',
            p.rating AS '관람 등급',
            p.details AS '상세 정보',
            p.image_url AS '공연 사진 URL',
            DATE_FORMAT(p.created_at, '%Y-%m-%d %H:%i') AS '등록일',
            p.created_by AS '등록자',
            DATE_FORMAT(p.updated_at, '%Y-%m-%d %H:%i') AS '마지막 수정일'
        FROM performances p
        LEFT JOIN ticket_purchases t
            ON p.performance_id = t.performance_id
        WHERE p.category = :category
        GROUP BY p.performance_id
        ORDER BY p.event_datetime ASC
    )";

    QSqlQuery query(db);
    query.prepare(queryStr);
    query.bindValue(":category", category);

    if (!query.exec()) {
        qDebug() << "쿼리 실행 실패:" << query.lastError().text();
        return;
    }

    // m_model->setQuery(query);
    m_model->setQuery(std::move(query)); // 경고 제거
}

void ManagePerfomance::onCategoryChanged(int index)
{
    Q_UNUSED(index);
    loadPerformances(ui->comboBox->currentText());
}

void ManagePerfomance::reload()
{
    // 기존 테이블 불러오는 로직 재호출
    // 예: DB에서 공연 리스트 SELECT 해서 QTableView에 세팅
    loadPerformances(ui->comboBox->currentText());
}

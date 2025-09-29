#include "searchper.h"
#include "ui_searchper.h"

SearchPer::SearchPer(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::SearchPer)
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

    // 카테고리 변경
    connect(ui->comboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SearchPer::onCategoryChanged);

    // 행 클릭시 해당 공연 상세페이지 이동
    connect(ui->tableView, &QTableView::doubleClicked, this, &SearchPer::onTableRowClicked);

    // 기본 카테고리 로드
    loadPerformances(ui->comboBox->currentText());
}

SearchPer::~SearchPer()
{
    delete ui;
}

void SearchPer::loadPerformances(const QString &category)
{
    QSqlDatabase db = DatabaseManager::getDatabase();

    QString queryStr = R"(
        SELECT
            p.name AS '공연명',
            DATE_FORMAT(p.event_datetime, '%Y-%m-%d %H:%i') AS '일시',
            p.location AS '장소',
            (p.total_seats - IFNULL(COUNT(t.ticket_id), 0)) AS '남은 좌석 수',
            p.price AS '가격',
            p.rating AS '관람 등급'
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

    m_model->setQuery(std::move(query));
}

void SearchPer::onCategoryChanged(int index)
{
    Q_UNUSED(index);
    loadPerformances(ui->comboBox->currentText());
}

void SearchPer::onTableRowClicked(const QModelIndex &index)
{
    if (!index.isValid())
        return;

    // 클릭한 행 전체를 가져오기
    int row = index.row();

    // 공연명(0번 컬럼) 가져오기
    QString performanceName = m_model->data(m_model->index(row, 0)).toString();
    QString eventTime       = m_model->data(m_model->index(row, 1)).toString();
    QString location        = m_model->data(m_model->index(row, 2)).toString();

    qDebug() << "클릭된 공연:" << performanceName
             << "| 일시:" << eventTime
             << "| 장소:" << location;

    QString category = ui->comboBox->currentText();
    emit showPerInfo(category, performanceName, eventTime, location);
}

QString SearchPer::currentCategory() const
{
    return ui->comboBox->currentText();
}

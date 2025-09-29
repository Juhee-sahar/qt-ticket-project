#include "mypage.h"
#include "ui_mypage.h"

MyPage::MyPage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MyPage)
{
    ui->setupUi(this);

    // 모델 초기화
    m_model = new QSqlQueryModel(this);

    setupTableView();
}

MyPage::~MyPage()
{
    delete ui;
}

void MyPage::setupTableView()
{
    ui->tableView->setModel(m_model);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->horizontalHeader()->setStretchLastSection(true);
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);

    connect(ui->tableView, &QTableView::doubleClicked, this, &MyPage::onTableRowClicked);
}

void MyPage::loadMyPage()
{
    QSqlDatabase db = DatabaseManager::getDatabase();
    QString userId = SessionManager::instance().userId();

    if (!db.isOpen()) {
        qDebug() << "DB 연결 실패!";
        return;
    }

    QString queryStr = R"(
        SELECT performance_name AS '공연명',
               DATE_FORMAT(event_datetime, '%Y-%m-%d %H:%i') AS '일시',
               location AS '장소',
               status AS '티켓 상태',
               created_at AS '구매 시간'
        FROM ticket_purchases
        WHERE user_id = :userId
        ORDER BY event_datetime ASC
    )";

    QSqlQuery query(db);
    query.prepare(queryStr);
    query.bindValue(":userId", userId);

    if (!query.exec())
    {
        qDebug() << "쿼리 실패:" << query.lastError().text();
        return;
    }

    m_model->setQuery(std::move(query));
}

void MyPage::onTableRowClicked(const QModelIndex &index)
{
    if (!index.isValid())
        return;

    int row = index.row();

    // 컬럼 순서에 맞춰 가져오기
    QString performanceName = m_model->data(m_model->index(row, 0)).toString(); // 공연명
    QString eventTime       = m_model->data(m_model->index(row, 1)).toString(); // 일시
    QString location        = m_model->data(m_model->index(row, 2)).toString(); // 장소
    QString category        = m_model->data(m_model->index(row, 5)).toString(); // 관람 등급 또는 카테고리

    qDebug() << "카테고리:" << category
             << "| 공연:" << performanceName
             << "| 일시:" << eventTime
             << "| 장소:" << location;

    emit showCheckTicket(category, performanceName, eventTime, location);
}

// void MyPage::loadMyPage()
// {
//     QSqlDatabase db = DatabaseManager::getDatabase();

//     QString queryStr = R"(
//         SELECT performance_name AS '공연명',
//                DATE_FORMAT(event_datetime, '%Y-%m-%d %H:%i') AS '일시',
//                location AS '장소',
//                status AS '티켓 상태',
//                created_at AS '구매 시간',
//                rating AS '관람 등급'
//         FROM ticket_purchases
//         WHERE user_id = :user_id
//         ORDER BY event_datetime ASC
//     )";

//     QString userId = SessionManager::instance().userId();

//     QSqlQuery query(db);
//     query.prepare(queryStr);
//     query.bindValue(":user_id", userId);

//     if (!query.exec()) {
//         qDebug() << "쿼리 실행 실패:" << query.lastError().text();
//         return;
//     }

//     // m_model->setQuery(query);
//     m_model->setQuery(std::move(query)); // 경고 제거
// }

// void MyPage::onTableRowClicked(const QModelIndex &index)
// {
//     if (!index.isValid())
//         return;

//     // 클릭한 행 전체를 가져오기
//     int row = index.row();

//     // 공연명(0번 컬럼) 가져오기
//     QString category = m_model->data(m_model->index(row, 0)).toString();
//     QString performanceName = m_model->data(m_model->index(row, 1)).toString();
//     QString eventTime       = m_model->data(m_model->index(row, 2)).toString();
//     QString location        = m_model->data(m_model->index(row, 3)).toString();

//     qDebug() << "카테고리:" << category
//              << "| 클릭된 공연:" << performanceName
//              << "| 일시:" << eventTime
//              << "| 장소:" << location;

//     emit showTicketCheck(category, performanceName, eventTime, location);
// }

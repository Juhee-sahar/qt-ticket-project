#ifndef MYPAGE_H
#define MYPAGE_H

#include <QWidget>

#include <QSqlDatabase>
#include <QSqlQueryModel>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QPixmap>
#include <QMessageBox>
#include <QTableView>
#include <QHeaderView>
#include <QAbstractItemView>

#include "databasemanager.h"
#include "sessionmanager.h"

namespace Ui {
class MyPage;
}

class MyPage : public QWidget
{
    Q_OBJECT

public:
    explicit MyPage(QWidget *parent = nullptr);
    ~MyPage();

    // 마이페이지 데이터를 불러오는 공개 함수
    void loadMyPage();

signals :
    void showCheckTicket(const QString &category, const QString &name, const QString &date, const QString &place);

private slots :
    void onTableRowClicked(const QModelIndex &index);

private:
    Ui::MyPage *ui;

    QSqlQueryModel *m_model = new QSqlQueryModel(this);

    void setupTableView();
};

#endif // MYPAGE_H

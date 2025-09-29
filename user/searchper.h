#ifndef SEARCHPER_H
#define SEARCHPER_H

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

namespace Ui {
class SearchPer;
}

class SearchPer : public QWidget
{
    Q_OBJECT

public:
    explicit SearchPer(QWidget *parent = nullptr);
    ~SearchPer();

    void loadPerformances(const QString &category);
    QString currentCategory() const;

signals :
    void showPerInfo(const QString &category, const QString &name, const QString &date, const QString &place);
//     void showLogin();
//     void showMyPage();

private slots :
    // 카테고리 변경
    void onCategoryChanged(int index);
    void onTableRowClicked(const QModelIndex &index);

private:
    Ui::SearchPer *ui;

    QSqlQueryModel *m_model = new QSqlQueryModel(this);

};

#endif // SEARCHPER_H

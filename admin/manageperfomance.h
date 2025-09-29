#ifndef MANAGEPERFOMANCE_H
#define MANAGEPERFOMANCE_H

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
class ManagePerfomance;
}

class ManagePerfomance : public QWidget
{
    Q_OBJECT

public:
    explicit ManagePerfomance(QWidget *parent = nullptr);
    ~ManagePerfomance();

    void reload();   // 강제 리로드용 메서드

signals :
    // 공연 등록으로
    void showPerAdd();

private slots :
    // 공연 수정
    // bool editPerformance();
    // 공연 삭제
    // bool delPerformance();
    // 카테고리 변경
    void onCategoryChanged(int index);

private:
    Ui::ManagePerfomance *ui;

    QSqlQueryModel *m_model = new QSqlQueryModel(this);

    void loadPerformances(const QString &category);
};




#endif // MANAGEPERFOMANCE_H

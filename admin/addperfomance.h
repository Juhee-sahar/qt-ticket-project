#ifndef ADDPERFOMANCE_H
#define ADDPERFOMANCE_H

#include <QWidget>

#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QDebug>

#include <QUuid>
#include <QFileDialog>
#include <QFile>
#include <QDir>

#include "databasemanager.h"
#include "sessionmanager.h"

namespace Ui {
class AddPerfomance;
}

class AddPerfomance : public QWidget
{
    Q_OBJECT

public:
    explicit AddPerfomance(QWidget *parent = nullptr);
    ~AddPerfomance();

signals :
    void addSuccess();

private slots :
    void onComfirmClicked();
    void onImgBtnClicked();

private:
    Ui::AddPerfomance *ui;

    QString m_imageDbPath; // DB에 저장할 프로젝트 내부 이미지 경로

    bool insertPerformance(const QString &category,
                           const QString &name,
                           const QDateTime &datetime,
                           const QString &location,
                           int totalSeats,
                           int price,
                           const QString &rating,
                           const QString &details,
                           const QString &createdBy,
                           const QString &imageUrl = "");

    void resetInputs();
};

#endif // ADDPERFOMANCE_H

#ifndef PERINFO_H
#define PERINFO_H

#include <QWidget>

#include <QFile>

#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QMessageBox>

namespace Ui {
class PerInfo;
}

class PerInfo : public QWidget
{
    Q_OBJECT

public:
    explicit PerInfo(QWidget *parent = nullptr);
    ~PerInfo();

signals :
    void showPayment(int id);

public slots :
    void loadPerformance(const QString &name, const QString &date, const QString &place);

private slots :
    void on_btnPayment_clicked();

private:
    Ui::PerInfo *ui;

    int perId = 0;
};

#endif // PERINFO_H

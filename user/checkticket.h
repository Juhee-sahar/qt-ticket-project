#ifndef CHECKTICKET_H
#define CHECKTICKET_H

#include <QWidget>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QPixmap>
#include <QMessageBox>

#include "databasemanager.h"

namespace Ui {
class CheckTicket;
}

class CheckTicket : public QWidget
{
    Q_OBJECT

public:
    explicit CheckTicket(QWidget *parent = nullptr);
    ~CheckTicket();

    // 티켓 정보 로드
    void loadTicket(const QString &performanceName,
                    const QString &eventDate,
                    const QString &location,
                    const QString &userId);

private:
    Ui::CheckTicket *ui;

    void loadTicketFromDB(const QString &performanceName,
                          const QString &eventDate,
                          const QString &location,
                          const QString &userId);
};

#endif // CHECKTICKET_H

#ifndef LOGIN_H
#define LOGIN_H

#include <QWidget>

#include <QSqlDatabase>
#include <QCryptographicHash>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QDebug>

#include "databasemanager.h"
#include "sessionmanager.h"

namespace Ui {
class Login;
}

class Login : public QWidget
{
    Q_OBJECT

public:
    explicit Login(QWidget *parent = nullptr);
    ~Login();

signals :
    void loginSuccess();
    void showJoinUser();

private slots :
    void onClickedLogin();

private:
    Ui::Login *ui;

    // 로그인 검증
    bool verifyLogin(const QString &id, const QString &pwd);
    void resetInputs();
};

#endif // LOGIN_H

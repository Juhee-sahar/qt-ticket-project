#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStack>
#include <QHBoxLayout>
#include <QStackedWidget>

#include "sessionmanager.h"

#include "toolbar.h"
#include "checkticket.h"
#include "joinuser.h"
#include "login.h"
#include "mypage.h"
#include "payment.h"
#include "perinfo.h"
#include "searchper.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

signals :
    void loadPerformance(const QString &name, const QString &date, const QString &place);
    void loadPayment(int perId);

private slots :
    void toolbarLeftClicked();
    void showSearchPer();
    void showJoinUser();
    void showMyPage();
    void successPayment();
    void showCheckTicket(const QString &category, const QString &name, const QString &date, const QString &place);
    void showPerInfo(const QString &category, const QString &name, const QString &date, const QString &place);
    void showPayment(int perId);
    void loginSuccess();

private:
    Ui::MainWindow *ui;

    Toolbar *toolbar;
    CheckTicket *checkTicket;
    JoinUser *joinUser;
    Login *login;
    MyPage *myPage;
    Payment *payment;
    PerInfo *perInfo;
    SearchPer *searchPer;


    QStack<QWidget*> history;   // <-- 페이지 히스토리
};
#endif // MAINWINDOW_H

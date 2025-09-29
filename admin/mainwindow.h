#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#pragma once

#include <QMainWindow>
#include <QStack>
#include <QHBoxLayout>
#include <QStackedWidget>

#include "toolbar.h"

#include "login.h"
#include "dashboard.h"
#include "manageperfomance.h"
#include "addperfomance.h"
#include "checkticket.h"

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

private slots :
    void backClicked();
    void showDashboard();
    void showManagePer();
    void showCheckTicket();
    void showAddPer();
    void successAddPerformance();

private:
    Ui::MainWindow *ui;

    Toolbar *toolbar;
    Login *login;
    Dashboard *dashboard;
    ManagePerfomance *managePer;
    AddPerfomance *addPer;
    CheckTicket *checkTicket;

    QStack<QWidget*> history;   // <-- 페이지 히스토리
};
#endif // MAINWINDOW_H

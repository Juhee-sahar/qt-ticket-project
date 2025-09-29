#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Toolbar Ui
    toolbar = new Toolbar(this);
    ui->toolbar->addWidget(toolbar);

    // 페이지
    login = new Login(this);
    dashboard = new Dashboard(this);
    managePer = new ManagePerfomance(this);
    checkTicket = new CheckTicket(this);
    addPer = new AddPerfomance(this);

    // 페이지 Ui
    ui->stackedWidget->addWidget(login);
    ui->stackedWidget->addWidget(dashboard);
    ui->stackedWidget->addWidget(managePer);
    ui->stackedWidget->addWidget(checkTicket);
    ui->stackedWidget->addWidget(addPer);

    // 초기 페이지
    ui->stackedWidget->setCurrentWidget(login);
    toolbar->setTitle("로그인");
    toolbar->setBackBtn("");

    // 슬롯
    connect(toolbar, &Toolbar::backClicked, this, &MainWindow::backClicked);
    // “로그인 성공 후”에는 history.clear();
    connect(login, &Login::loginSuccess, this, &MainWindow::showDashboard);
    connect(dashboard, &Dashboard::showPerManage, this, &MainWindow::showManagePer);
    connect(dashboard, &Dashboard::showCheckTicket, this, &MainWindow::showCheckTicket);
    connect(managePer, &ManagePerfomance::showPerAdd, this, &MainWindow::showAddPer);
    connect(addPer, &AddPerfomance::addSuccess, this, &MainWindow::successAddPerformance);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// 툴바 뒤로가기 클릭
void MainWindow::backClicked()
{
    if (!history.isEmpty())
    {
        QWidget *prev = history.pop();
        ui->stackedWidget->setCurrentWidget(prev);
        toolbar->setBackBtn("<");

        if (prev == login)
        {
            toolbar->setBackBtn("");
            toolbar->setTitle("로그인");
        }
        else if (prev == dashboard)
        {
            toolbar->setBackBtn("로그아웃");
            toolbar->setTitle("대시보드");
        }
        else if (prev == managePer) toolbar->setTitle("공연 관리");
        else if (prev == checkTicket) toolbar->setTitle("티켓 검증");
        else if (prev == addPer)    toolbar->setTitle("공연 등록");
    }
    else
    {
        // 히스토리가 비어 있으면 로그인 화면으로
        ui->stackedWidget->setCurrentWidget(login);
        toolbar->setTitle("로그인");
        toolbar->setBackBtn("");
    }
}

// 대시보드로
void MainWindow::showDashboard()
{
    history.push(ui->stackedWidget->currentWidget());
    ui->stackedWidget->setCurrentWidget(dashboard);
    toolbar->setTitle("대시보드");
    toolbar->setBackBtn("로그아웃");
}

// 공연 관리로
void MainWindow::showManagePer()
{
    if (!history.isEmpty() && history.top() == addPer)
    {
        history.pop();
    }

    history.push(ui->stackedWidget->currentWidget());
    ui->stackedWidget->setCurrentWidget(managePer);

    // 페이지 진입 시 강제로 테이블 새로고침
    managePer->reload();

    toolbar->setTitle("공연 관리");
    toolbar->setBackBtn("<");
}

// 티켓 검증으로
void MainWindow::showCheckTicket()
{
    history.push(ui->stackedWidget->currentWidget());
    ui->stackedWidget->setCurrentWidget(checkTicket);

    checkTicket->reload();

    toolbar->setTitle("티켓 검증");
    toolbar->setBackBtn("<");
}

// 공연 등록으로
void MainWindow::showAddPer()
{
    history.push(ui->stackedWidget->currentWidget());
    ui->stackedWidget->setCurrentWidget(addPer);
    toolbar->setTitle("공연 등록");
    toolbar->setBackBtn("<");
}

void MainWindow::successAddPerformance()
{
    history.clear();
    history.push(dashboard);

    ui->stackedWidget->setCurrentWidget(managePer);
    managePer->reload();   // 등록 후 바로 리로드

    toolbar->setTitle("공연 관리");
    toolbar->setBackBtn("<");
}

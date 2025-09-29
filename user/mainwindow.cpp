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

    checkTicket = new CheckTicket(this);
    joinUser = new JoinUser(this);
    login = new Login(this);
    myPage = new MyPage(this);
    payment = new Payment(this);
    perInfo = new PerInfo(this);
    searchPer = new SearchPer(this);

    ui->stackedWidget->addWidget(searchPer);
    ui->stackedWidget->addWidget(checkTicket);
    ui->stackedWidget->addWidget(joinUser);
    ui->stackedWidget->addWidget(login);
    ui->stackedWidget->addWidget(myPage);
    ui->stackedWidget->addWidget(payment);
    ui->stackedWidget->addWidget(perInfo);

    // 초기 페이지
    ui->stackedWidget->setCurrentWidget(searchPer);
    toolbar->setTitle("공연 조회");
    toolbar->setLeftBtn("로그인");
    toolbar->setRightBtn("");

    // 슬롯
    connect(toolbar, &Toolbar::toolbarLeftClicked, this, &MainWindow::toolbarLeftClicked);
    connect(login, &Login::loginSuccess, this, &MainWindow::loginSuccess);
    connect(login, &Login::showJoinUser, this, &MainWindow::showJoinUser);
    connect(searchPer, &SearchPer::showPerInfo, this, &MainWindow::showPerInfo);
    connect(perInfo, &PerInfo::showPayment, this, &MainWindow::showPayment);
    connect(payment, &Payment::successPayment, this, &MainWindow::successPayment);
    connect(myPage, &MyPage::showCheckTicket, this, &MainWindow::showCheckTicket);

    connect(this, &MainWindow::loadPerformance, perInfo, &PerInfo::loadPerformance);
    connect(this, &MainWindow::loadPayment, payment, &Payment::loadPayment);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// 로그인 성공
void MainWindow::loginSuccess()
{
    history.clear();
    ui->stackedWidget->setCurrentWidget(searchPer);
    toolbar->setTitle("공연 조회");
    toolbar->setLeftBtn("마이페이지");
    toolbar->setRightBtn("로그아웃");
}

// 툴바 뒤로가기 클릭
void MainWindow::toolbarLeftClicked()
{

    if (SessionManager::instance().isLoggedIn())
    {
        toolbar->setRightBtn("로그아웃");
    }
    else
    {
        toolbar->setRightBtn("");
    }


    if (!history.isEmpty())
    {
        QWidget *prev = history.pop();
        ui->stackedWidget->setCurrentWidget(prev);
        toolbar->setLeftBtn("<");

        // 공연 조회
        if (prev == searchPer)
        {
            toolbar->setTitle("공연 조회");
            searchPer->loadPerformances(searchPer->currentCategory());
            if (SessionManager::instance().isLoggedIn())
            {
                toolbar->setLeftBtn("마이페이지");
            }
            else
            {
                toolbar->setLeftBtn("로그인");
            }
        }
        // 로그인
        else if (prev == login)
        {
            toolbar->setTitle("로그인");
        }
        // 회원 가입
        else if (prev == joinUser)
        {
            toolbar->setTitle("회원 가입");
        }
        // 마이페이지
        else if (prev == myPage){

            toolbar->setTitle("마이페이지");
            myPage->loadMyPage();
        }
        // 티켓 확인
        else if (prev == checkTicket)
        {
            toolbar->setTitle("티켓 확인");
        }
        // 결제
        else if (prev == payment)
        {
            toolbar->setTitle("결제");
        }
        // // 공연 상세페이지
        // else if (prev == perInfo)
        // {
        //     toolbar->setTitle("상세페이지");
        // }
    }
    else
    {
        // 히스토리가 비어 있으면 공연 조회 화면
        history.push(ui->stackedWidget->currentWidget());

        if (SessionManager::instance().isLoggedIn())
        {
            toolbar->setTitle("마이페이지");
            toolbar->setLeftBtn("<");
            myPage->loadMyPage();
            ui->stackedWidget->setCurrentWidget(myPage);
        }
        else
        {
            toolbar->setTitle("로그인");
            toolbar->setLeftBtn("<");
            ui->stackedWidget->setCurrentWidget(login);
        }

    }
}

void MainWindow::showSearchPer()
{
    history.push(ui->stackedWidget->currentWidget());
    ui->stackedWidget->setCurrentWidget(searchPer);

    if (SessionManager::instance().isLoggedIn())
    {
        toolbar->setLeftBtn("마이페이지");
    }
    else
    {
        toolbar->setLeftBtn("로그인");
    }
    toolbar->setTitle("로그인");
}

// void MainWindow::showLogin()
// {
//     history.push(ui->stackedWidget->currentWidget());
//     ui->stackedWidget->setCurrentWidget(login);
//     toolbar->setTitle("로그인");
// }

void MainWindow::showJoinUser()
{
    history.push(ui->stackedWidget->currentWidget());
    ui->stackedWidget->setCurrentWidget(joinUser);
    toolbar->setTitle("회원 가입");
}

void MainWindow::showMyPage()
{
    history.push(ui->stackedWidget->currentWidget());

    myPage->loadMyPage();

    ui->stackedWidget->setCurrentWidget(myPage);
    toolbar->setTitle("마이페이지");
}

void MainWindow::showCheckTicket(const QString &category, const QString &name, const QString &date, const QString &place)
{
    history.push(ui->stackedWidget->currentWidget());
    checkTicket->loadTicket(name, date, place, SessionManager::instance().userId());
    ui->stackedWidget->setCurrentWidget(checkTicket);
    toolbar->setTitle("티켓 확인");
}

void MainWindow::showPerInfo(const QString &category, const QString &name, const QString &date, const QString &place)
{
    history.push(ui->stackedWidget->currentWidget());
    ui->stackedWidget->setCurrentWidget(perInfo);
    toolbar->setTitle(category);
    toolbar->setLeftBtn("<");

    emit loadPerformance(name, date, place);
}

void MainWindow::showPayment(int PerId)
{
    // qDebug() << "결제할 공연 ID:" << PerId;
    // stackedWidget 전환 + 결제페이지 load(performanceId) 호출
    // history.push(ui->stackedWidget->currentWidget());
    ui->stackedWidget->setCurrentWidget(payment);
    toolbar->setTitle("결제");

    emit loadPayment(PerId);
}


void MainWindow::successPayment()
{
    history.clear();
    history.push(searchPer);

    // 마이페이지 직접 전환
    ui->stackedWidget->setCurrentWidget(myPage);
    myPage->loadMyPage();
    toolbar->setTitle("마이페이지");
    toolbar->setLeftBtn("<");
}

#include "dashboard.h"
#include "ui_dashboard.h"

Dashboard::Dashboard(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Dashboard)
{
    ui->setupUi(this);

    connect(ui->per1btn, &QPushButton::clicked, this, &Dashboard::showPerManage);
    connect(ui->per2btn, &QPushButton::clicked, this, &Dashboard::showCheckTicket);
}

Dashboard::~Dashboard()
{
    delete ui;
}

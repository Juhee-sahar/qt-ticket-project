#include "joinuser.h"
#include "ui_joinuser.h"

JoinUser::JoinUser(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::JoinUser)
{
    ui->setupUi(this);
}

JoinUser::~JoinUser()
{
    delete ui;
}

#include "toolbar.h"
#include "ui_toolbar.h"

Toolbar::Toolbar(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Toolbar)
{
    ui->setupUi(this);

    connect(ui->leftBtn, &QPushButton::clicked, this, &Toolbar::toolbarLeftClicked);
    connect(ui->leftBtn, &QPushButton::clicked, this, &Toolbar::toolbarRightClicked);
}

Toolbar::~Toolbar()
{
    delete ui;
}


void Toolbar::setTitle(const QString &title)
{
    ui->titleLabel->setText(title);
}

void Toolbar::setLeftBtn(const QString &text)
{
    ui->leftBtn->setText(text);
}


void Toolbar::setRightBtn(const QString &text)
{
    ui->rightBtn->setText(text);
}

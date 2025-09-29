#include "toolbar.h"
#include "ui_toolbar.h"

Toolbar::Toolbar(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Toolbar)
{
    ui->setupUi(this);

    connect(ui->backBtn, &QPushButton::clicked, this, &Toolbar::backClicked);
}

Toolbar::~Toolbar()
{
    delete ui;
}


void Toolbar::setTitle(const QString &title)
{
    ui->titleLabel->setText(title);
}


void Toolbar::setBackBtn(const QString &title)
{
    ui->backBtn->setText(title);
}

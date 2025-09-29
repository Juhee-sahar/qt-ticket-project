#include "login.h"
#include "ui_login.h"

Login::Login(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Login)
{
    ui->setupUi(this);

    connect(ui->loginBtn, &QPushButton::clicked, this, &Login::onClickedLogin);
    connect(ui->joinUserBtn, &QPushButton::clicked, this, &Login::showJoinUser);

    // DB 연결 시도
    DatabaseManager::getDatabase();
}

Login::~Login()
{
    delete ui;
}

bool Login::verifyLogin(const QString &adminId, const QString &password)
{
    // SHA-256 해시 처리
    QByteArray passwordHash = QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256).toHex();

    QSqlQuery query;
    query.prepare(R"(
        SELECT user_id
        FROM users
        WHERE password = :password_hash
    )");
    query.bindValue(":user_id", adminId);
    query.bindValue(":password_hash", QString(passwordHash));

    if (!query.exec()) {
        qDebug() << "쿼리 실행 실패:" << query.lastError().text();
        return false;
    }

    return query.next(); // 결과가 있으면 로그인 성공
}

void Login::onClickedLogin()
{
    QString id = ui->idEdit->text().trimmed();
    QString pwd = ui->pwdEdit->text();

    if (id.isEmpty() || pwd.isEmpty()) {
        ui->msgLabel->setText("아이디와 비밀번호를 입력하세요.");
        return;
    }

    if (verifyLogin(id, pwd)) {
        SessionManager::instance().login(id);

        // 성공 시 mainwindow 로 시그널
        emit loginSuccess();
        resetInputs();
    } else {
        ui->msgLabel->setText("아이디 또는 비밀번호를 확인하세요.");
    }
}

void Login::resetInputs()
{
    ui->idEdit->clear();
    ui->pwdEdit->clear();
    ui->msgLabel->clear();
}

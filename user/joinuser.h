#ifndef JOINUSER_H
#define JOINUSER_H

#include <QWidget>

namespace Ui {
class JoinUser;
}

class JoinUser : public QWidget
{
    Q_OBJECT

public:
    explicit JoinUser(QWidget *parent = nullptr);
    ~JoinUser();

private:
    Ui::JoinUser *ui;
};

#endif // JOINUSER_H

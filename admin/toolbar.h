#ifndef TOOLBAR_H
#define TOOLBAR_H

#include <QWidget>

namespace Ui {
class Toolbar;
}

class Toolbar : public QWidget
{
    Q_OBJECT

public:
    explicit Toolbar(QWidget *parent = nullptr);
    ~Toolbar();

    void setTitle(const QString &title);
    void setBackBtn(const QString &title);

signals :
    void backClicked();

private:
    Ui::Toolbar *ui;
};

#endif // TOOLBAR_H

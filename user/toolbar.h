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
    void setLeftBtn(const QString &title);
    void setRightBtn(const QString &title);

signals :
    void toolbarLeftClicked();
    void toolbarRightClicked();

private:
    Ui::Toolbar *ui;
};

#endif // TOOLBAR_H

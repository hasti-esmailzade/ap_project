#ifndef FIRST_PAGE_H
#define FIRST_PAGE_H

#include <QMainWindow>
#include <QLabel>
#include "logpage.h"
#include "signup.h"

namespace Ui {
class First_page;
}

class First_page : public QMainWindow
{
    Q_OBJECT

public:
    explicit First_page(QWidget *parent = nullptr);
    ~First_page();

private slots:
    void on_SignUp_PushPutton_clicked();

    void on_Login_PushButton_clicked();

private:
    Ui::First_page *ui;
    LogPage *login_page;
    SignUp *sign_up_page;

};

#endif // FIRST_PAGE_H

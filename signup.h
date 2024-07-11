#ifndef SIGNUP_H
#define SIGNUP_H

#include <QMainWindow>
#include <QLabel>
#include <QLineEdit>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QCryptographicHash>
#include <QString>
#include <QVector>
#include "person.h"
#include "logpage.h"
#include <QFile>


namespace Ui {
class SignUp;
}

class SignUp : public QMainWindow
{
    Q_OBJECT

public:
    explicit SignUp(QWidget *parent = nullptr);
    ~SignUp();
    void validateUsername();
    void validateEmail();
    void validatePassword();
    void validatePhoneNumber();
    void ReadFromFile();
    void WriteOnFile();

private slots:
    void on_Next_PushButton_clicked();

private:
    Ui::SignUp *ui;
    QVector<person> persons;
    bool IsValidUsername;
    bool IsValidPassword;
    bool IsValidEmail;
    bool IsValidPhone;

    LogPage *login_page;
};

#endif // SIGNUP_H

#ifndef FORGOTPASSWORD_H
#define FORGOTPASSWORD_H

#include <QMainWindow>
#include <QLabel>
#include <QVector>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QCryptographicHash>
#include <QString>
#include <QLineEdit>
#include <QFile>
#include <QDebug>
#include "person.h"

namespace Ui {
class ForgotPassword;
}

class ForgotPassword : public QMainWindow
{
    Q_OBJECT

public:
    explicit ForgotPassword(QWidget *parent = nullptr);
    ~ForgotPassword();
    void validatePassword();
    void CheckUsername();
    void CheckPhone();
    void ReadFromFile();
    void WriteOnFile();

private slots:
    void on_Next_pushButton_clicked();

private:
    Ui::ForgotPassword *ui;
    bool IsMatch;
    bool IsValidPassword;
    QVector<person> persons;

};

#endif // FORGOTPASSWORD_H

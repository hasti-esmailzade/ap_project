#ifndef LOGPAGE_H
#define LOGPAGE_H

#include <QMainWindow>
#include <QLabel>
#include <QVector>
#include <QCryptographicHash>
#include <QString>
#include <QLineEdit>
#include <QFile>
#include <QDebug>
#include "person.h"
#include "forgotpassword.h"

namespace Ui {
class LogPage;
}

class LogPage : public QMainWindow
{
    Q_OBJECT

public:
    explicit LogPage(QWidget *parent = nullptr);
    ~LogPage();
    void ReadFromFile();
    void CheckUsername();
    void CheckPassword();


private slots:
    void on_Next_pushButton_clicked();

    void on_Forgot_pushButton_clicked();

private:
    Ui::LogPage *ui;
    QVector<person> persons;
    bool CorrectPass;

    ForgotPassword *forgot_page;
};

#endif // LOGPAGE_H

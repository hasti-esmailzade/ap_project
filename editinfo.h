#ifndef EDITINFO_H
#define EDITINFO_H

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
class EditInfo;
}

class EditInfo : public QMainWindow
{
    Q_OBJECT

public:
    explicit EditInfo(QWidget *parent = nullptr);
    ~EditInfo();
    void validateUsername();
    void validateEmail();
    void validatePassword();
    void validatePhoneNumber();
    void ReadFromFile();
    void WriteOnFile();

private slots:
    void on_ok_pushButton_clicked();

private:
    Ui::EditInfo *ui;
    QVector<person> persons;
    bool CorrectPass;
    bool IsValidPassword;
    bool IsValidEmail;
    bool IsValidPhone;

};

#endif // EDITINFO_H

#pragma once
#include <QString>
class person {
    QString name, username, phone, email, password;
public:
    QString Get_Name() const { return name; }
    QString Get_UserName() const { return username; }
    QString Get_PhoneNumber() const { return phone; }
    QString Get_Email() const { return email; }
    QString Get_Password() const { return password; }
    void Set_Name(const QString& v) { name=v; }
    void Set_UserName(const QString& v) { username=v; }
    void Set_PhoneNumber(const QString& v) { phone=v; }
    void Set_Email(const QString& v) { email=v; }
    void Set_password(const QString& v) { password=v; }
};

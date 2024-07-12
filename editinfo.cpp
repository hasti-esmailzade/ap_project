#include "editinfo.h"
#include "ui_editinfo.h"

#include <QDebug>

EditInfo::EditInfo(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::EditInfo)
{
    ui->setupUi(this);

    QLabel *backgroundLabel = new QLabel(this);
    QPixmap background(":/img/pictures/first_page_bckgrnd.jpg");
    backgroundLabel->setPixmap(background);
    backgroundLabel->setScaledContents(true);

    this->setFixedSize(background.width(), background.height());

    backgroundLabel->setGeometry(0, 0, this->width(), this->height());
    backgroundLabel->lower();

    ReadFromFile();

    connect(ui->Email_lineEdit,&QLineEdit::textChanged,this,&EditInfo::validateEmail);
    connect(ui->Username_lineEdit,&QLineEdit::textChanged,this,&EditInfo::validateUsername);
    connect(ui->Password_lineEdit,&QLineEdit::textChanged,this,&EditInfo::validatePassword);
    connect(ui->Phone_lineEdit,&QLineEdit::textChanged,this,&EditInfo::validatePhoneNumber);
}

EditInfo::~EditInfo()
{
    delete ui;
}

void EditInfo::validateUsername()
{
    bool UsernameFound = false;
    QString username = ui->Username_lineEdit->text();
    QPalette palette = ui->lValidUsername->palette();

    for (person &p : persons) {
        if(p.Get_UserName() == username){
            UsernameFound = true;
            break;
        }
    }

    if(!UsernameFound){
        ui->lValidUsername->setText("Usernam is not found!");
        palette.setColor(QPalette::WindowText, Qt::red);
    }
    else if (UsernameFound ){
        ui->lValidUsername->setText("");
        palette.setColor(QPalette::WindowText, Qt::green);
    }
    ui->lValidUsername->setPalette(palette);
}

void EditInfo::validateEmail()
{
    QPalette palette = ui->lValidEmail->palette();
    if(CorrectPass){
        QString email = ui->Email_lineEdit->text();
        const QString emailPattern = R"((^[a-zA-Z0-9_.+-]+@[a-zA-Z0-9-]+\.[a-zA-Z0-9-.]+$))";
        QRegularExpression regex(emailPattern);
        QRegularExpressionValidator validator(regex);
        int pos = 0;



        if (validator.validate(email, pos) == QValidator::Acceptable) {
            ui->lValidEmail->setText("");
            palette.setColor(QPalette::WindowText, Qt::green);
            IsValidEmail = true;

        } else {
            ui->lValidEmail->setText("Email is invalid!");
            palette.setColor(QPalette::WindowText, Qt::red);
            IsValidEmail = false;
        }
    }
    else{
        ui->lValidEmail->setText("Please enter the correct password first!");
        palette.setColor(QPalette::WindowText, Qt::red);
        IsValidEmail = false;
    }
    ui->lValidEmail->setPalette(palette);
}

void EditInfo::validatePassword()
{
    QString username = ui->Username_lineEdit->text();
    QString _password = ui->Password_lineEdit->text();
    QByteArray bytes = QCryptographicHash::hash(_password.toUtf8(), QCryptographicHash::Md4);
    QString digest = QString(bytes.toHex());
    _password = digest;

    CorrectPass = false;

    for (person &p : persons) {
        if(p.Get_UserName() == username){
            if(p.Get_Password() == _password){
                CorrectPass = true;
                break;
            }
        }
    }

    QPalette palette = ui->lValidPassword->palette();


    if(!CorrectPass){
        ui->lValidPassword->setText("Password is wrong!");
        palette.setColor(QPalette::WindowText, Qt::red);
    }
    else{
        ui->lValidPassword->setText("");
        palette.setColor(QPalette::WindowText, Qt::green);
    }

    ui->lValidPassword->setPalette(palette);
}

void EditInfo::validatePhoneNumber()
{
    QPalette palette = ui->lValidPhoneNumber->palette();
    if(CorrectPass){
        QString phoneNumber = ui->Phone_lineEdit->text();
        const QString phonePattern = R"(^(\+98|0)?9\d{9}$)";
        QRegularExpression regex(phonePattern);
        QRegularExpressionValidator validator(regex);
        int pos = 0;

        if (validator.validate(phoneNumber, pos) == QValidator::Acceptable) {
            ui->lValidPhoneNumber->setText("");
            palette.setColor(QPalette::WindowText, Qt::green);
            IsValidPhone = true;
        } else {
            ui->lValidPhoneNumber->setText("Phone number is invalid!");
            palette.setColor(QPalette::WindowText, Qt::red);
            IsValidPhone = false;
        }
    }
    else{
        ui->lValidPhoneNumber->setText("Please enter the correct password first!");
        palette.setColor(QPalette::WindowText, Qt::red);
        IsValidPhone = false;
    }

    ui->lValidPhoneNumber->setPalette(palette);
}

void EditInfo::ReadFromFile()
{
    QFile file("UsersInfo.txt");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Cannot open file for reading.";
    }
    QTextStream in(&file);
    while (!in.atEnd()) {
        person p;
        QString name = in.readLine().trimmed();
        QString username = in.readLine().trimmed();
        QString phoneNumber = in.readLine().trimmed();
        QString email = in.readLine().trimmed();
        QString password = in.readLine().trimmed();

        p.Set_UserName(username);
        p.Set_Name(name);
        p.Set_PhoneNumber(phoneNumber);
        p.Set_Email(email);
        p.Set_password(password);

        persons.append(p);
    }

    file.close();
}

void EditInfo::WriteOnFile()
{
    QString _name = ui->Name_lineEdit->text();
    QString _username = ui->Username_lineEdit->text();
    QString _phone = ui->Phone_lineEdit->text();
    QString _email = ui->Email_lineEdit->text();
    QString _password = ui->Password_lineEdit->text();
    QByteArray bytes = QCryptographicHash::hash(_password.toUtf8(), QCryptographicHash::Md4);
    QString digest = QString(bytes.toHex());
    _password = digest;

    for (person &p : persons) {
        if(p.Get_UserName() == _username){
            if(p.Get_Password() == _password){
                p.Set_Name(_name);
                p.Set_Email(_email);
                p.Set_PhoneNumber(_phone);
                break;
            }
        }
    }

    QFile file("UsersInfo.txt");
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "Cannot open file for writing.";
        return;
    }
    QTextStream out(&file);
    for (person &p : persons) {
        out << p.Get_Name() << "\n";
        out << p.Get_UserName() << "\n";
        out << p.Get_PhoneNumber() << "\n";
        out << p.Get_Email() << "\n";
        out << p.Get_Password() << "\n";
    }
    file.close();
}

void EditInfo::on_ok_pushButton_clicked()
{
    if(CorrectPass && IsValidEmail && IsValidPhone){
        WriteOnFile();
    }
    this->hide();
    delete this;
    return;
}


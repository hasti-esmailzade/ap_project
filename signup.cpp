#include "signup.h"
#include "ui_signup.h"

SignUp::SignUp(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::SignUp)
{
    ui->setupUi(this);

    QLabel *backgroundLabel = new QLabel(this);
    QPixmap background(":/img/pictures/first_page_bckgrnd.jpg");
    backgroundLabel->setPixmap(background);
    backgroundLabel->setScaledContents(true);

    this->setFixedSize(background.width(), background.height());

    backgroundLabel->setGeometry(0, 0, this->width(), this->height());
    backgroundLabel->lower();

    // Connect the textChanged signals to their respective validation slots
    connect(ui->Email_lineEdit, &QLineEdit::textChanged, this, &SignUp::validateEmail);
    connect(ui->Phone_lineEdit, &QLineEdit::textChanged, this, &SignUp::validatePhoneNumber);
    connect(ui->Password_lineEdit, &QLineEdit::textChanged, this, &SignUp::validatePassword);
    connect(ui->Username_lineEdit, &QLineEdit::textChanged,this,&SignUp::validateUsername);
    ReadFromFile();

}

void SignUp::validateEmail()
{
    QString email = ui->Email_lineEdit->text();
    const QString emailPattern = R"((^[a-zA-Z0-9_.+-]+@[a-zA-Z0-9-]+\.[a-zA-Z0-9-.]+$))";
    QRegularExpression regex(emailPattern);
    QRegularExpressionValidator validator(regex);
    int pos = 0;

    QPalette palette = ui->lValidEmail->palette();

    if (validator.validate(email, pos) == QValidator::Acceptable) {
        ui->lValidEmail->setText("Email is valid!");
        palette.setColor(QPalette::WindowText, Qt::green);
        IsValidEmail = true;

    } else {
        ui->lValidEmail->setText("Email is invalid!");
        palette.setColor(QPalette::WindowText, Qt::red);
        IsValidEmail = false;
    }

    ui->lValidEmail->setPalette(palette);
}

void SignUp::validatePhoneNumber()
{
    QString phoneNumber = ui->Phone_lineEdit->text();
    const QString phonePattern = R"(^(\+98|0)?9\d{9}$)";
    QRegularExpression regex(phonePattern);
    QRegularExpressionValidator validator(regex);
    int pos = 0;

    QPalette palette = ui->lValidPhoneNumber->palette();

    if (validator.validate(phoneNumber, pos) == QValidator::Acceptable) {
        ui->lValidPhoneNumber->setText("Phone number is valid!");
        palette.setColor(QPalette::WindowText, Qt::green);
        IsValidPhone = true;
    } else {
        ui->lValidPhoneNumber->setText("Phone number is invalid!");
        palette.setColor(QPalette::WindowText, Qt::red);
        IsValidPhone = false;
    }

    ui->lValidPhoneNumber->setPalette(palette);
}

void SignUp::ReadFromFile()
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

void SignUp::WriteOnFile()
{

    QString _name = ui->Name_lineEdit->text();
    QString _username = ui->Username_lineEdit->text();
    QString _phone = ui->Phone_lineEdit->text();
    QString _email = ui->Email_lineEdit->text();
    QString _password = ui->Password_lineEdit->text();
    QByteArray bytes = QCryptographicHash::hash(_password.toUtf8(), QCryptographicHash::Md4);
    QString digest = QString(bytes.toHex());
    _password = digest;

    QFile file("UsersInfo.txt");

    if (!file.open(QIODevice::Append | QIODevice::Text)) {
        qWarning() << "Cannot open file for writing.";
        return;
    }

    QTextStream out(&file);
    out << _name << "\n" << _username << "\n" << _phone << "\n" << _email << "\n" << _password << "\n";
    file.flush();
    file.close();

}

void SignUp::validatePassword()
{
    QString password = ui->Password_lineEdit->text();
    const QString passwordPattern = R"((?=.*[a-z])(?=.*[A-Z])(?=.*\d)[A-Za-z\d]{8,})";
    QRegularExpression regex(passwordPattern);
    QRegularExpressionValidator validator(regex);
    int pos = 0;

    QPalette palette = ui->lValidPassword->palette();

    if (validator.validate(password, pos) == QValidator::Acceptable) {
        ui->lValidPassword->setText("Password is strong!");
        palette.setColor(QPalette::WindowText, Qt::green);
        IsValidPassword = true;
    } else {
        ui->lValidPassword->setText("Password is weak!");
        palette.setColor(QPalette::WindowText, Qt::red);
        IsValidPassword = false;
    }

    ui->lValidPassword->setPalette(palette);
}

void SignUp::validateUsername()
{
    IsValidUsername = true;
    QString username = ui->Username_lineEdit->text();
    QPalette palette = ui->lValidUsername->palette();
    for (person &p : persons) {
        if(p.Get_UserName() == username){
            IsValidUsername = false;
            break;
        }
    }
    if(IsValidUsername){
        ui->lValidUsername->setText("Username is valid.");
        palette.setColor(QPalette::WindowText, Qt::green);
    }
    else{
        ui->lValidUsername->setText("Username has already been taken!");
        palette.setColor(QPalette::WindowText, Qt::red);
    }
    ui->lValidUsername->setPalette(palette);

}

SignUp::~SignUp()
{
    delete ui;
}

void SignUp::on_Next_PushButton_clicked()
{
    if ( IsValidEmail && IsValidPassword && IsValidPhone && IsValidUsername){
        WriteOnFile();
    }
    login_page = new LogPage();
    login_page->show();
    this->hide();

}


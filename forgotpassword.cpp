#include "forgotpassword.h"
#include "ui_forgotpassword.h"

ForgotPassword::ForgotPassword(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::ForgotPassword)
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

    connect(ui->Username_lineEdit,&QLineEdit::textChanged,this,&ForgotPassword::CheckUsername);
    connect(ui->Phone_lineEdit,&QLineEdit::textChanged,this,&ForgotPassword::CheckPhone);
    connect(ui->Password_lineEdit,&QLineEdit::textChanged,this,&ForgotPassword::validatePassword);
}

void ForgotPassword::validatePassword()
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
void ForgotPassword::CheckUsername()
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

void ForgotPassword::CheckPhone()
{
    QString username = ui->Username_lineEdit->text();
    QString _phone = ui->Phone_lineEdit->text();

    IsMatch = false;

    for (person &p : persons) {
        if(p.Get_UserName() == username){
            if(p.Get_PhoneNumber() == _phone){
                IsMatch = true;
            }
        }
    }

    QPalette palette = ui->Match_label->palette();


    if(!IsMatch){
        ui->Match_label->setText("Phone number is wrong!");
        palette.setColor(QPalette::WindowText, Qt::red);
    }
    else{
        ui->Match_label->setText("");
        palette.setColor(QPalette::WindowText, Qt::green);
    }

    ui->Match_label->setPalette(palette);
}

void ForgotPassword::ReadFromFile()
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

ForgotPassword::~ForgotPassword()
{
    delete ui;
}

void ForgotPassword::on_Next_pushButton_clicked()
{
    if(IsMatch && IsValidPassword){
        WriteOnFile();
    }
    this->hide();
}

void ForgotPassword::WriteOnFile()
{
    QString username = ui->Username_lineEdit->text();
    QString _phone = ui->Phone_lineEdit->text();
    QString pass = ui->Password_lineEdit->text();

    QByteArray bytes = QCryptographicHash::hash(pass.toUtf8(), QCryptographicHash::Md4);
    QString digest = QString(bytes.toHex());
    pass = digest;

    for (person &p : persons) {
        if(p.Get_UserName() == username){
            if(p.Get_PhoneNumber() == _phone){
                p.Set_password(pass);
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


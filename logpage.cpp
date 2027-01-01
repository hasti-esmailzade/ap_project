#include "logpage.h"
#include "game_menu.h"
#include "ui_logpage.h"

LogPage::LogPage(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::LogPage)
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
    connect(ui->Usernamel_lineEdit, &QLineEdit::textChanged, this, &LogPage::CheckUsername);
    connect(ui->Password_lineEdit, &QLineEdit::textChanged, this, &LogPage::CheckPassword);
}

LogPage::~LogPage()
{
    delete ui;
}

void LogPage::ReadFromFile()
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

void LogPage::CheckUsername()
{

    bool UsernameFound = false;
    QString username = ui->Usernamel_lineEdit->text();
    QPalette palette = ui->Username_lable->palette();

    for (person &p : persons) {
        if(p.Get_UserName() == username){
            UsernameFound = true;
            break;
        }
    }

    if(!UsernameFound){
        ui->Username_lable->setText("Usernam is not found!");
        palette.setColor(QPalette::WindowText, Qt::red);
    }
    else if (UsernameFound ){
        ui->Username_lable->setText("");
        palette.setColor(QPalette::WindowText, Qt::green);
    }
    ui->Username_lable->setPalette(palette);
}

void LogPage::CheckPassword()
{
    QString username = ui->Usernamel_lineEdit->text();
    QString _password = ui->Password_lineEdit->text();
    QByteArray bytes = QCryptographicHash::hash(_password.toUtf8(), QCryptographicHash::Sha256);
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

    QPalette palette = ui->Password_label->palette();


    if(!CorrectPass){
        ui->Password_label->setText("Password is wrong!");
        palette.setColor(QPalette::WindowText, Qt::red);
    }
    else{
        ui->Password_label->setText("");
        palette.setColor(QPalette::WindowText, Qt::green);
    }

    ui->Password_label->setPalette(palette);
}

void LogPage::on_Next_pushButton_clicked()
{
    CheckPassword();
    if (!CorrectPass) return;
    auto *menu = new Game_Menu();
    menu->setAttribute(Qt::WA_DeleteOnClose);
    menu->show();
    hide();
}


void LogPage::on_Forgot_pushButton_clicked()
{
    forgot_page = new ForgotPassword();
    forgot_page->show();
    this->hide();
}


#include "first_page.h"
#include "ui_first_page.h"
#include <QDebug>
First_page::First_page(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::First_page)
{
    ui->setupUi(this);

    QLabel *backgroundLabel = new QLabel(this);
    QPixmap background(":/img/pictures/first_page_bckgrnd.jpg");
    backgroundLabel->setPixmap(background);
    backgroundLabel->setScaledContents(true);

    this->setFixedSize(background.width(), background.height());

    backgroundLabel->setGeometry(0, 0, this->width(), this->height());
    backgroundLabel->lower();
}

First_page::~First_page()
{
    delete ui;
}

void First_page::on_SignUp_PushPutton_clicked()
{
    sign_up_page = new SignUp();
    sign_up_page->show();
    this->hide();
}


void First_page::on_Login_PushButton_clicked()
{
    login_page = new LogPage();
    login_page->show();
    this->hide();
}


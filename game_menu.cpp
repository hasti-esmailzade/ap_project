#include "game_menu.h"
#include "plantscreen.h"
#include "zombiescreen.h"
#include "ui_game_menu.h"

Game_Menu::Game_Menu(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Game_Menu)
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

Game_Menu::~Game_Menu()
{
    delete ui;
}

void Game_Menu::on_edit_pushButton_clicked()
{
    this->hide();
    Edit_page = new EditInfo();
    Edit_page->show();
}


void Game_Menu::on_start_pushButton_clicked()
{
    auto *left = new plantScreen();
    auto *right = new zombiescreen();
    left->setAttribute(Qt::WA_DeleteOnClose);
    right->setAttribute(Qt::WA_DeleteOnClose);
    left->show();
    right->show();
}


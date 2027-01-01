#ifndef GAME_MENU_H
#define GAME_MENU_H

#include <QMainWindow>
#include <QLabel>
#include <QVector>
#include <QCryptographicHash>
#include <QString>
#include <QLineEdit>
#include <QFile>
#include <QDebug>
#include "person.h"
#include "editinfo.h"

namespace Ui {
class Game_Menu;
}

class Game_Menu : public QMainWindow
{
    Q_OBJECT

public:
    explicit Game_Menu(QWidget *parent = nullptr);
    ~Game_Menu();

private slots:
    void on_edit_pushButton_clicked();
    void on_start_pushButton_clicked();

private:
    Ui::Game_Menu *ui;
    EditInfo *Edit_page;
};

#endif // GAME_MENU_H

#ifndef ZOMBIESCREEN_H
#define ZOMBIESCREEN_H

#include <QGraphicsView>
#include <QWidget>
#include <QMainWindow>
#include <QGraphicsScene>
#include <brain.h>
#include <zombieshop.h>

class zombiescreen :public QGraphicsView
{
private:
    QGraphicsScene *scene;
    brain *Brain;
    zombieshop *shop;

public:
    zombiescreen();
};

#endif // ZOMBIESCREEN_H

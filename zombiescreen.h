#ifndef ZOMBIESCREEN_H
#define ZOMBIESCREEN_H

#include <QGraphicsView>
#include <QWidget>
#include <QMainWindow>
#include <QGraphicsScene>
#include <brain.h>
#include "zombiecard.h"
#include "zombie.h"
#include <QDebug>
class zombiescreen :public QGraphicsView
{
private:
    QGraphicsScene *scene;
    brain *Brain;

    int zombie_type = 0;

    RegularCard *_regular;
    RegularCard *dragged_regular = nullptr;

    LeafHeadCard *_leafhead;
    LeafHeadCard *dragged_leafhead = nullptr;

    TallZombieCard *_tall_z;
    TallZombieCard *dragged_tall_z = nullptr;

    BucketHeadCard *_bucket;
    BucketHeadCard *dragged_bucket = nullptr;

    AstronautCard *_astronaut;
    AstronautCard *dragged_astronaut = nullptr;

    PurpleHairCard *_purple_z;
    PurpleHairCard *dragged_purple = nullptr;

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

signals:
    void zombieAdded(int zombieType, int x, int y);

public:
    zombiescreen();
    int Round_X(int x);
    int Round_Y(int y);
};

#endif // ZOMBIESCREEN_H

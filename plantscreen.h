#ifndef PLANTSCREEN_H
#define PLANTSCREEN_H

#include <QGraphicsView>
#include <QWidget>
#include <QMainWindow>
#include <QGraphicsScene>
#include <QPixmap>
#include <QGraphicsPixmapItem>
#include <sun.h>
#include "plant.h"
#include "plantcard.h"
#include <QGraphicsPixmapItem>
#include "zombie.h"
class plantScreen :public QGraphicsView
{
private:
    QGraphicsScene *scene;
    sun *Sun;

    Regular_zombie *r;
    Tall_zombie *t;

    int plant_type = 0;

    PeashooterCard *_peashooter;
    PeashooterCard *dragged_peashooter = nullptr;

    Two_PeashooterCard *_two_peashooter;
    Two_PeashooterCard *dragged_two_peashooter = nullptr;

    WalnutCard *_walnut;
    WalnutCard *dragged_walnut = nullptr;

    BoomerangCard *_boomerang;
    BoomerangCard *dragged_boomerang = nullptr;

    JalapenoCard *_jalapeno;
    JalapenoCard *dragged_jalapeno = nullptr;

    Plum_MineCard *_plum_mine;
    Plum_MineCard *dragged_plum_mine = nullptr;

    bool IsFree[6][6];

    //QGraphicsPixmapItem *sun;
    QLabel *scoreSunLabel;
    QTimer *ShowTimerSun;
    QTimer *HideTimerSun;
    int scoreSun=0;

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private slots:
    void ShowBrain();
    void HideBrain();

public:
    plantScreen();
    int Round_X(int x);
    int Round_Y(int y);
    bool CheckFree(int x, int y);
    void MakeFull(int x, int y);


};

#endif // PLANTSCREEN_H

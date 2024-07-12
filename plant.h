#ifndef PLANT_H
#define PLANT_H

#include <QObject>
#include <QGraphicsPixmapItem>
#include "bullet.h"
#include "boomerangbullet.h"
#include <QGraphicsRectItem>
#include <QPen>
#include <QBrush>

class plant : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT
public:
    explicit plant(QObject *parent = nullptr);
    plant(int _health, int _Firing_Rate, int _Attack_power, int _sun_need);
    void decrease_health(int);
    int get_Health();
protected:
    int health;
    int Firing_Rate;
    int Attack_power;
    int sun_need;
public slots:
    void shoot();
protected:
    QTimer *shootTimer;
};
class Peashooter : public plant{
public:
    Peashooter();
};
class Two_Peashooter : public plant
{
public:
    Two_Peashooter();
};

class Walnut : public plant
{
public:
    Walnut();
};

class Plum_Mine : public plant
{
public:
    Plum_Mine();
    void Plum_attack();
};

class Jalapeno : public plant
{
public:
    Jalapeno();
    QGraphicsRectItem *highlightRect;
    void Attack_Jalapeno();
    void delete_jalapeno();
};

class Boomerang : public plant {
    Q_OBJECT
public:
    Boomerang();

public slots:
    void shoot();

private:
    bool has_shot;
};

#endif // PLANT_H

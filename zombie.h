#ifndef ZOMBIE_H
#define ZOMBIE_H

#include <QObject>
#include <QGraphicsPixmapItem>
#include <QTimer>
#include "plant.h"
class zombie : public QObject , public QGraphicsPixmapItem
{
    Q_OBJECT
public:
    explicit zombie(QObject *parent = nullptr);
    zombie(int _health, int _movement_delay, int _attackPower,double _time_between_Attacks, int _brain_need);
    //virtual ~zombie();
    int get_Health();
    int get_Movement_delay();
    int get_Attack_power();
    double get_Time_between_Attacks();
    int get_Brain_need();
    void set_Health(int);
    void set_Movement_delay(int);
    void set_Attack_power(int);
    void set_Time_between_Attacks(double);
    void set_Brain_need(int);
    void decrease_health(int);

    QTimer *movementTimer;

    bool isCollidingWithPlant = false;

protected:
    int Health;
    int Movement_delay;
    int Attack_power;
    double Time_between_Attacks;
    int Brain_need;

public slots:
    void moveLeft();
};
class Regular_zombie : public zombie {
    Q_OBJECT
public:
    Regular_zombie();
};

class BucketHead_zombie : public zombie
{
    Q_OBJECT
public:
    BucketHead_zombie();
};

class LeafHead_zombie : public zombie
{
    Q_OBJECT
public:
    LeafHead_zombie();
};

class Tall_zombie : public zombie
{
    Q_OBJECT
public:
    Tall_zombie();
private slots:
    void moveLeft();
};

class Astronaut_zombie : public zombie
{
    Q_OBJECT
public:
    Astronaut_zombie();
};

class PurpleHair_zombie : public zombie
{
    Q_OBJECT
public:
    PurpleHair_zombie();
};

#endif // ZOMBIE_H

#ifndef ZOMBIE_H
#define ZOMBIE_H

#include <QGraphicsPixmapItem>
#include <QObject>

class zombie : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT
protected:
    int Health;
    int Movement_delay;
    int Attack_power;
    double Time_between_Attacks;
    int Brain_need;
public:
    zombie(const QString &imagePath, int health, int movement_delay, int attackPower,double time_between_Attacks, int brain_need);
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
};

class Regular_zombie : public zombie
{
public:
    Regular_zombie();
};

class BucketHead_zombie : public zombie
{
public:
    BucketHead_zombie();
};

class LeafHead_zombie : public zombie
{
public:
    LeafHead_zombie();
};

class Tall_zombie : public zombie
{
public:
    Tall_zombie();
};

class Astronaut_zombie : public zombie
{
public:
    Astronaut_zombie();
};

class PurpleHair_zombie : public zombie
{
public:
    PurpleHair_zombie();
};

#endif // ZOMBIE_H

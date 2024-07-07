#ifndef PLANT_H
#define PLANT_H

#include <QObject>
#include <QGraphicsPixmapItem>

class plant : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT
protected:
    int Health;
    int Firing_Rate;
    int Attack_power;
    int sun_need;

public:
    plant(const QString &imagePath, int health, int firingRate, int attackPower, int sunNeed);
    virtual ~plant();
    int get_Health() const;
    int get_Firing_Rate() const;
    int get_Attack_power() const;
    int get_sun_need() const;
    void set_Health(int health);
    void set_Firing_Rate(int firingRate);
    void set_Attack_power(int attackPower);
    void set_sun_need(int sunNeed);
};

class Peashooter : public plant
{
public:
    Peashooter(QPointF position);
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
};

class Jalapeno : public plant
{
public:
    Jalapeno();
};

class Boomerang : public plant
{
public:
    Boomerang();
};

#endif // PLANT_H

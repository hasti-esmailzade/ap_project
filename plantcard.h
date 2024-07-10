#ifndef PLANTCARD_H
#define PLANTCARD_H

#include <QObject>
#include <QGraphicsPixmapItem>

class plantCard : public QObject , public QGraphicsPixmapItem
{
    Q_OBJECT
public:
    explicit plantCard(QObject *parent = nullptr);
    plantCard(int _health, int _Firing_Rate, int _Attack_power, int _sun_need);
protected:
    int health;
    int Firing_Rate;
    int Attack_power;
    int sun_need;

};
class PeashooterCard : public plantCard{
public:
    PeashooterCard();
};
class Two_PeashooterCard : public plantCard
{
public:
    Two_PeashooterCard();
};

class WalnutCard : public plantCard
{
public:
    WalnutCard();
};

class Plum_MineCard : public plantCard
{
public:
    Plum_MineCard();
};

class JalapenoCard : public plantCard
{
public:
    JalapenoCard();
};

class BoomerangCard : public plantCard
{
public:
    BoomerangCard();
};
#endif // PLANTCARD_H

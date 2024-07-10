#include "plantcard.h"

plantCard::plantCard(QObject *parent)
    : QObject{parent}
{}

plantCard::plantCard(int _health, int _Firing_Rate, int _Attack_power, int _sun_need)
{
    health = _health;
    Firing_Rate = _Firing_Rate;
    Attack_power = _Attack_power;
    sun_need = _sun_need;
}

PeashooterCard::PeashooterCard()
{
    setPixmap(QPixmap(":/img/pictures/transparent plants/peashooter transparent.png"));
}

Two_PeashooterCard::Two_PeashooterCard()
{
    setPixmap(QPixmap(":/img/pictures/transparent plants/two_peashooter_transparent.png"));
}

WalnutCard::WalnutCard()
{
    setPixmap(QPixmap(":/img/pictures/transparent plants/walnut_transparent.png"));
}

Plum_MineCard::Plum_MineCard()
{
    setPixmap(QPixmap(":/img/pictures/transparent plants/plum mine_transparent.png"));
}

JalapenoCard::JalapenoCard()
{
    setPixmap(QPixmap(":/img/pictures/transparent plants/jalapino_transparent.png"));
}

BoomerangCard::BoomerangCard()
{
    setPixmap(QPixmap(":/img/pictures/transparent plants/boomrang_transparent.png"));
}

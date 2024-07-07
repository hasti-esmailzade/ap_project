#include "plant.h"

plant::plant(const QString &imagePath, int health, int firingRate, int attackPower, int sunNeed)
    :Health(health), Firing_Rate(firingRate), Attack_power(attackPower), sun_need(sunNeed)
{
    setPixmap(QPixmap(imagePath));
}

plant::~plant(){}

// Getters
int plant::get_Health() const { return Health; }
int plant::get_Firing_Rate() const { return Firing_Rate; }
int plant::get_Attack_power() const { return Attack_power; }
int plant::get_sun_need() const { return sun_need; }

// Setters
void plant::set_Health(int health) { Health = health; }
void plant::set_Firing_Rate(int firingRate) { Firing_Rate = firingRate; }
void plant::set_Attack_power(int attackPower) { Attack_power = attackPower; }
void plant::set_sun_need(int sunNeed) { sun_need = sunNeed; }

// Derived classes with specific images and properties
Peashooter::Peashooter(QPointF position) : plant(":/img/pictures/peashooter.png", 200, 1, 15, 50)
{
    setPos(position);
}

Two_Peashooter::Two_Peashooter()
    : plant(":/img/pictures/two_peashooter.png", 200, 1, 40, 100) {}

Walnut::Walnut()
    : plant(":/img/pictures/walnut.png", 400, 0, 0, 100) {}

Plum_Mine::Plum_Mine()
    : plant(":/img/pictures/plum_mine.png", 0, 0, 500, 175) {}

Jalapeno::Jalapeno()
    : plant(":/img/pictures/jalapeno.png", 0, 0, 300, 150) {}

Boomerang::Boomerang()
    : plant(":/img/pictures/boomerang.png", 200, 1, 30, 125) {}

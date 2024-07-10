
#include "plant.h"
#include <QDebug>
plant::plant(QObject *parent)
    : QObject{parent}
{}

plant::plant(int _health, int _Firing_Rate, int _Attack_power, int _sun_need)
{
    health = _health;
    Firing_Rate = _Firing_Rate;
    Attack_power = _Attack_power;
    sun_need = _sun_need;
}

void plant::shoot()
{
    bullet *newBullet = new bullet(Attack_power);
    newBullet->setPos(x()+50, y()); // Set initial position of the bullet
    scene()->addItem(newBullet);
}

void plant::decrease_health(int damage){
    this->health -= damage;
    qDebug() << health << "\n";
}

int plant::get_Health()
{
    return health;
}

Peashooter::Peashooter():plant(200,1,15,50)
{
    setPixmap(QPixmap(":/img/pictures/transparent plants/peashooter transparent.png"));
    shootTimer = new QTimer(this);
    connect(shootTimer, &QTimer::timeout, this, &plant::shoot);
    shootTimer->start(500); // Shoot a bullet every 500ms
}

Two_Peashooter::Two_Peashooter():plant(200,1,40,100)
{
    setPixmap(QPixmap(":/img/pictures/transparent plants/two_peashooter_transparent.png"));
    shootTimer = new QTimer(this);
    connect(shootTimer, &QTimer::timeout, this, &plant::shoot);
    shootTimer->start(500); // Shoot a bullet every 500ms
}

Walnut::Walnut():plant(400,0,0,100)
{
    setPixmap(QPixmap(":/img/pictures/transparent plants/walnut_transparent.png"));
}

Plum_Mine::Plum_Mine():plant(0,0,200,175)
{
    setPixmap(QPixmap(":/img/pictures/transparent plants/plum mine_transparent.png"));
}

Jalapeno::Jalapeno():plant(0,0,300,150)
{
    setPixmap(QPixmap(":/img/pictures/transparent plants/jalapino_transparent.png"));
    ///highlightRect = new QGraphicsRectItem(100, this->pos().y(), 1000, 50);
    //highlightRect->setBrush(QColor(255, 0, 0, 128));
    //scene()->addItem(highlightRect);
}

Boomerang::Boomerang() : plant(200, 1, 15, 125) {
    setPixmap(QPixmap(":/img/pictures/transparent plants/boomrang_transparent.png"));
    QTimer::singleShot(000, this, &Boomerang::shoot);
}

void Boomerang::shoot(){
    // Create bullets going right and left
    BoomerangBullet* bulletRight = new BoomerangBullet(15, BoomerangBullet::Right);
    BoomerangBullet* bulletLeft = new BoomerangBullet(15, BoomerangBullet::Left);

    bulletRight->setPos(x() + 10, y() + 20);
    bulletLeft->setPos(x() + 10, y() + 20);

    scene()->addItem(bulletRight);
    scene()->addItem(bulletLeft);

    scene()->addItem(this);
}

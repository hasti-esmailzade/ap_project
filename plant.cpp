#include "bullet.h"
#include "boomerangbullet.h"
#include "zombie.h"
#include "QGraphicsScene"
#include "QTimer"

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
    if (!scene() || !isVisible()) return;
    bullet *newBullet = new bullet(Attack_power);
    newBullet->setPos(x()+50, y()); // Set initial position of the bullet
    scene()->addItem(newBullet);
}

void plant::decrease_health(int damage){
    health = qMax(0, health - qMax(0, damage));
    if (health == 0) hide();
    qDebug() << "health plant:" << health << "\n";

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

void Plum_Mine::Plum_attack()
{
    QList<QGraphicsItem*> itemList = scene()->items();
    for (int i=0;i<itemList.size();i++)
    {
        if(typeid(*(itemList[i]))==typeid(zombie) && itemList[i]->x()<x()+70 && x()-70 <itemList[i]->x() && itemList[i]->y()<y()+70 && y()-70 <itemList[i]->y())
        {
            zombie *collidingZombie = dynamic_cast<zombie*>(itemList[i]);
            if (collidingZombie)
            {
                scene()->removeItem(this);
                collidingZombie->decrease_health(Attack_power);
            }
        }
    }
}

Jalapeno::Jalapeno():plant(0,0,300,150)
{
    setPixmap(QPixmap(":/img/pictures/transparent plants/jalapino_transparent.png"));

}

void Jalapeno::Attack_Jalapeno()
{
    highlightRect = new QGraphicsRectItem(110, this->pos().y(), 930, 65);
    highlightRect->setBrush(QColor(255, 0, 0, 128));
    scene()->addItem(highlightRect);
    QList<QGraphicsItem*> itemList = scene()->items();
    //should check
    for (QGraphicsItem* item : itemList) {

        if (item->pos().y()>=110 && item->pos().y()<=1030 ) {
            zombie* _zombie = dynamic_cast<zombie*>(item);
            if (_zombie) {
                _zombie->decrease_health(300);
                if (_zombie->get_Health() == 0) {
                    scene()->removeItem(_zombie);
                    _zombie->deleteLater();
                }
            }
        }
    }

    QTimer *timer = new QTimer(this);
    connect(timer,&QTimer::timeout, this,&Jalapeno::delete_jalapeno);
    timer->setSingleShot(true);
    timer->start(1000);

}

void Jalapeno::delete_jalapeno()
{
    delete highlightRect;
    highlightRect = nullptr;
    this->hide();
}

Boomerang::Boomerang() : plant(200, 1, 15, 125) {
    setPixmap(QPixmap(":/img/pictures/transparent plants/boomrang_transparent.png"));
    QTimer::singleShot(000, this, &Boomerang::shoot);
}

void Boomerang::shoot(){
    if (!scene() || !isVisible()) return;
    // Create bullets going right and left
    BoomerangBullet* bulletRight = new BoomerangBullet(15, BoomerangBullet::Right);
    BoomerangBullet* bulletLeft = new BoomerangBullet(15, BoomerangBullet::Left);

    bulletRight->setPos(x() + 10, y() + 20);
    bulletLeft->setPos(x() + 10, y() + 20);

    scene()->addItem(bulletRight);
    scene()->addItem(bulletLeft);

}

#include "bullet.h"

bullet::bullet(int _attackPower):attackPower(_attackPower)
{
    // drew the bullet
    setPixmap(QPixmap(":/img/pictures/pea.png"));
    setScale(0.055);
    // connect
    QTimer *timer = new QTimer(this); // Set this as the parent to manage the timer's lifecycle
    connect(timer, &QTimer::timeout, this, &bullet::move);

    timer->start(50);
}

void bullet::move()
{
    if (!scene() || scene()->property("finished").toBool()) return;
    //collides with zombie
    QList<QGraphicsItem*> colliding_items=collidingItems();
    for (int i=0;i<colliding_items.size();i++)
    {
        zombie *collidingZombie = dynamic_cast<zombie*>(colliding_items[i]);
        if (collidingZombie && collidingZombie->isVisible() && collidingZombie->get_Health()>0)
        {
            scene()->removeItem(this);
            collidingZombie->decrease_health(attackPower);// Assuming the bullet decreases health
            qDebug() << "attack : " << attackPower;
            delete this;
            return;
        }
    }
    // move bullet right
    setPos(x() + 10, y());
    if (pos().x() > 1000)
    {
        scene()->removeItem(this);
        delete this;
    }
}

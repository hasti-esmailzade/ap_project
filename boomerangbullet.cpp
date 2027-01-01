#include "boomerangbullet.h"
#include <QGraphicsScene>
#include <QList>
#include "zombie.h"
#include <QDebug>

BoomerangBullet::BoomerangBullet(int attack_power, Direction direction, QGraphicsItem* parent)
    : QObject(), QGraphicsPixmapItem(parent), attack_power(attack_power), direction(direction) {
    setPixmap(QPixmap(":/img/pictures/boomerang_bullet.png"));
    setScale(0.04);
    QTimer* timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &BoomerangBullet::move);
    timer->start(100); // سرعت تایمر را افزایش دهید تا حرکت بومرنگ سریع‌تر شود
    qDebug() << "BoomerangBullet created";
}

void BoomerangBullet::move() {
    if (!scene() || scene()->property("finished").toBool()) return;
    if (direction == Right) {
        setPos(x() + 20, y()); // مقدار جابجایی در هر تیک را افزایش دهید تا سرعت بیشتر شود
        if (x() >= 1000) {
            scene()->removeItem(this);
            delete this;
            return;
        }
    } else { // direction == Left
        setPos(x() - 20, y()); // مقدار جابجایی در هر تیک را افزایش دهید تا سرعت بیشتر شود
        if (x() <= 115) {
            scene()->removeItem(this);
            delete this;
            return;
        }
    }

    // Check for collisions with zombies
    QList<QGraphicsItem*> colliding_items = collidingItems();
    for (QGraphicsItem* item : colliding_items) {
        zombie* collidingZombie = dynamic_cast<zombie*>(item);
        if (collidingZombie && collidingZombie->isVisible() && collidingZombie->get_Health()>0) {
            qDebug() << "BoomerangBullet hit a zombie";
            collidingZombie->decrease_health(attack_power);
            // بومرنگ ناپدید نشود و به حرکت ادامه دهد
        }
    }
}

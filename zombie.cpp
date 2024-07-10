#include "zombie.h"

zombie::zombie(QObject *parent)
    : QObject{parent}, isCollidingWithPlant(false) // Initialize the flag
{}

zombie::zombie(int _health, int _movement_delay, int _attackPower, double _time_between_Attacks ,int _brain_need)
    : Health(_health), Movement_delay(_movement_delay), Attack_power(_attackPower), Time_between_Attacks(_time_between_Attacks), Brain_need(_brain_need), isCollidingWithPlant(false) {
    movementTimer = new QTimer(this);
}

int zombie::get_Health() { return Health; }
int zombie::get_Movement_delay() { return Movement_delay; }
int zombie::get_Attack_power() { return Attack_power; }
double zombie::get_Time_between_Attacks() { return Time_between_Attacks; }
int zombie::get_Brain_need() { return Brain_need; }

void zombie::set_Health(int _Health) { Health = _Health; }
void zombie::set_Movement_delay(int _Movement_delay) { Movement_delay = _Movement_delay; }
void zombie::set_Attack_power(int _Attack_power) { Attack_power = _Attack_power; }
void zombie::set_Time_between_Attacks(double _Time_between_Attacks) { Time_between_Attacks = _Time_between_Attacks; }
void zombie::set_Brain_need(int _Brain_need) { Brain_need = _Brain_need; }

void zombie::decrease_health(int damage) {
    Health -= damage;
}

void zombie::moveLeft() {
    if (Health <= 0) {
        this->hide();
        return;
    }

    if (isCollidingWithPlant) {
        return; // Do not move if colliding with a plant
    }

    QList<QGraphicsItem*> colliding_items = collidingItems();
    for (int i = 0; i < colliding_items.size(); i++) {
        if (typeid(*(colliding_items[i])) == typeid(Walnut)) {
            break;
        } else {
            //qDebug() << "before casting\n";
            plant *collidingPlant = dynamic_cast<plant*>(colliding_items[i]);
            if (collidingPlant) {
                isCollidingWithPlant = true; // Set the flag to true
                collidingPlant->decrease_health(Attack_power); // Decrease plant health
                QTimer::singleShot(Time_between_Attacks * 1000, this, [=]() { // Attack interval
                    if (collidingPlant->get_Health() <= 0) {
                        isCollidingWithPlant = false; // Reset the flag once the plant is deleted
                    }
                    collidingPlant->decrease_health(Attack_power); // Keep attacking
                    moveLeft(); // Re-check for movement
                });
                return;
            }
        }
    }

    if (this->pos().x() > 105) {
        if (scene()) {
            setPos(x() - 1, y()); // Move the zombie to the left by 1 unit
        }
    } else {
        this->hide();
    }
    //qDebug() << Health;
}

Regular_zombie::Regular_zombie()
    : zombie(500, 1, 25, 1, 100) {
    setPixmap(QPixmap(":/img/pictures/transparent zombies/regular zombie_transparent.png")); // Set the image for the zombie
    connect(movementTimer, &QTimer::timeout, this, &zombie::moveLeft);
    movementTimer->start(Movement_delay * 22); // Start the timer with the movement delay
}

BucketHead_zombie::BucketHead_zombie()
    : zombie(1950, 2, 50, 1, 200) {
    setPixmap(QPixmap(":/img/pictures/transparent zombies/Bucket head zombie_trasparent.png"));
    connect(movementTimer, &QTimer::timeout, this, &zombie::moveLeft);
    movementTimer->start(Movement_delay * 22);
}

LeafHead_zombie::LeafHead_zombie()
    : zombie(800, 1, 25, 1, 150) {
    setPixmap(QPixmap(":/img/pictures/transparent zombies/leaf hair zombie_transparent.png"));
    connect(movementTimer, &QTimer::timeout, this, &zombie::moveLeft);
    movementTimer->start(Movement_delay * 22);
}

Tall_zombie::Tall_zombie()
    : zombie(500, 1, 30, 1, 150) {
    setPixmap(QPixmap(":/img/pictures/transparent zombies/tall zombie_transparent.png"));
    connect(movementTimer, &QTimer::timeout, this, &zombie::moveLeft);
    movementTimer->start(Movement_delay * 22);
}
void Tall_zombie::moveLeft() {
    if (Health <= 0) {
        this->hide();
        if (scene()) {
            scene()->removeItem(this);
        }
        delete this;
        return;
    }

    if (isCollidingWithPlant) {
        return; // Do not move if colliding with a plant
    }

    QList<QGraphicsItem*> colliding_items = collidingItems();
    for (int i = 0; i < colliding_items.size(); i++) {
        if (typeid(*(colliding_items[i])) == typeid(Walnut)) {
            break;
        } else {
            qDebug() << "before casting\n";
            plant *collidingPlant = dynamic_cast<plant*>(colliding_items[i]);
            qDebug() << "after casting\n";
            if (collidingPlant) {
                isCollidingWithPlant = true; // Set the flag to true
                collidingPlant->decrease_health(Attack_power); // Decrease plant health
                QTimer::singleShot(Time_between_Attacks * 1000, this, [=]() { // Attack interval
                    if (collidingPlant->get_Health() <= 0) {
                        isCollidingWithPlant = false; // Reset the flag once the plant is deleted
                    }
                    collidingPlant->decrease_health(Attack_power); // Keep attacking
                    moveLeft(); // Re-check for movement
                });
                return;
            }
        }
    }

    if (this->pos().x() > 105) {
        if (scene()) {
            setPos(x() - 1, y()); // Move the zombie to the left by 1 unit
        }
    } else {
        this->hide();
    }
}

Astronaut_zombie::Astronaut_zombie()
    : zombie(500, 1, 20, 1, 200) {
    setPixmap(QPixmap(":/img/pictures/transparent zombies/astronaut zombie_transparent.png"));
    connect(movementTimer, &QTimer::timeout, this, &zombie::moveLeft);
    movementTimer->start(Movement_delay * 22);
}

PurpleHair_zombie::PurpleHair_zombie()
    : zombie(4000, 1, 75, 0.5, 800) {
    setPixmap(QPixmap(":/img/pictures/transparent zombies/purple hair zombie_transparent.png"));
    connect(movementTimer, &QTimer::timeout, this, &zombie::moveLeft);
    movementTimer->start(Movement_delay * 22);
}

// boomerangbullet.h
#ifndef BOOMERANGBULLET_H
#define BOOMERANGBULLET_H

#include <QGraphicsPixmapItem>
#include <QObject>
#include <QTimer>

class BoomerangBullet : public QObject, public QGraphicsPixmapItem {
    Q_OBJECT
public:
    enum Direction { Right, Left };

    BoomerangBullet(int attack_power, Direction direction, QGraphicsItem* parent = nullptr);

public slots:
    void move();

private:
    int attack_power;
    Direction direction;
};

#endif // BOOMERANGBULLET_H

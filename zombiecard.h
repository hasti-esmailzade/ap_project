#ifndef ZOMBIECARD_H
#define ZOMBIECARD_H

#include <QObject>
#include <QGraphicsPixmapItem>

class zombieCard : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT
public:
    explicit zombieCard(QObject *parent = nullptr);
    zombieCard(int B_needed);
    int Get_Brain_neede();
private:
    int brain_needed;

};

class RegularCard : public zombieCard {
public:
    RegularCard();
};

class LeafHeadCard : public zombieCard {
public:
    LeafHeadCard();
};
class TallZombieCard : public zombieCard {
public:
    TallZombieCard();
};
class BucketHeadCard : public zombieCard {
public:
    BucketHeadCard();
};
class AstronautCard : public zombieCard {
public:
    AstronautCard();
};
class PurpleHairCard : public zombieCard {
public:
    PurpleHairCard();
};

#endif // ZOMBIECARD_H

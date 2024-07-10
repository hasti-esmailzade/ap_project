#include "zombiecard.h"

zombieCard::zombieCard(QObject *parent)
    : QObject{parent}
{}

zombieCard::zombieCard(int B_needed)
{
    brain_needed = B_needed;
}

int zombieCard::Get_Brain_neede()
{
    return brain_needed;
}

RegularCard::RegularCard() : zombieCard(100)
{
    setPixmap(QPixmap(":/img/pictures/transparent zombies/regular zombie_transparent.png"));
}

LeafHeadCard::LeafHeadCard() : zombieCard(150)
{
    setPixmap((QPixmap(":/img/pictures/transparent zombies/leaf hair zombie_transparent.png")));
}

TallZombieCard::TallZombieCard() : zombieCard(150)
{
    setPixmap(QPixmap(":/img/pictures/transparent zombies/tall zombie_transparent.png"));
}

BucketHeadCard::BucketHeadCard() : zombieCard(200)
{
    setPixmap(QPixmap(":/img/pictures/transparent zombies/Bucket head zombie_trasparent.png"));
}

AstronautCard::AstronautCard() : zombieCard(200)
{
    setPixmap(QPixmap(":/img/pictures/transparent zombies/astronaut zombie_transparent.png"));
}

PurpleHairCard::PurpleHairCard() : zombieCard(800)
{
    setPixmap(QPixmap(":/img/pictures/transparent zombies/purple hair zombie_transparent.png"));
}

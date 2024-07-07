#include "zombie.h"

zombie::zombie(const QString &imagePath, int health, int movement_delay, int attackPower, double time_between_Attacks ,int brain_need)
    :Health(health), Movement_delay(movement_delay), Attack_power(attackPower), Time_between_Attacks(time_between_Attacks),Brain_need(brain_need)
{
    setPixmap(QPixmap(imagePath));
}

int zombie:: get_Health() {return Health;}

int zombie::get_Movement_delay() {return Movement_delay;}

int zombie::get_Attack_power() {return Attack_power;}

double zombie::get_Time_between_Attacks() {return Time_between_Attacks;}

int zombie::get_Brain_need() {return Brain_need;}

void zombie::set_Health(int _Health)
{
    Health=_Health;
}

void zombie::set_Movement_delay(int _Movement_delay)
{
    Movement_delay=_Movement_delay;
}

void zombie::set_Attack_power(int _Attack_power)
{
    Attack_power=_Attack_power;
}

void zombie::set_Time_between_Attacks(double _Time_between_Attacks)
{
    Time_between_Attacks=_Time_between_Attacks;
}

void zombie::set_Brain_need(int _Brain_need)
{
    Brain_need=_Brain_need;
}

Regular_zombie::Regular_zombie()
    :zombie(":/img/pictures/transparent zombies/regular zombie_transparent.png",500,1,25,1,100)
{}

BucketHead_zombie::BucketHead_zombie()
    :zombie(":/img/pictures/transparent zombies/Bucket head zombie_trasparent.png",1950,2,50,1,200)
{}

LeafHead_zombie::LeafHead_zombie()
    :zombie(":/img/pictures/transparent zombies/leaf hair zombie_transparent.png",800,1,25,1,150)
{}

Tall_zombie::Tall_zombie()
    :zombie(":/img/pictures/transparent zombies/tall zombie_transparent.png",500,1,30,1,150)
{}

Astronaut_zombie::Astronaut_zombie()
    :zombie(":/img/pictures/transparent zombies/astronaut zombie_transparent.png",500,1,20,1,200)
{}

PurpleHair_zombie::PurpleHair_zombie()
    :zombie(":/img/pictures/transparent zombies/purple hair zombie_transparent.png",4000,1,75,0.5,800)
{}


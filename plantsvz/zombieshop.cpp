#include "zombieshop.h"

zombieshop::zombieshop(QGraphicsScene *_scene):scene(_scene)
{
    regular = new card(scene,"regular");
    bucketHead = new card(scene,"bucketHead");
    leafHead = new card(scene,"leafHead");
    tall = new card(scene,"tall");
    astronaut = new card(scene,"astronaut");
    purpleHair= new card(scene,"purpleHair");
}

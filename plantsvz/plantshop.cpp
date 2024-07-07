#include "plantshop.h"

plantshop::plantshop(QGraphicsScene *_scene):scene(_scene)
{
    peashooter = new card(scene,"peashooter");
    twoPeashooter = new card(scene,"twoPeashooter");
    walnut = new card(scene,"walnut");
    plumMine = new card(scene,"plumMine");
    jalapeno = new card(scene,"jalapeno");
    boomerang= new card(scene,"boomerang");
}

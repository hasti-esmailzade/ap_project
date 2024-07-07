#ifndef PLANTSHOP_H
#define PLANTSHOP_H

#include <card.h>

class plantshop
{
private:
    card *peashooter;
    card *twoPeashooter;
    card *walnut;
    card *plumMine;
    card *jalapeno;
    card *boomerang;
    QGraphicsScene *scene;
public:
    plantshop(QGraphicsScene *_scene);
};

#endif // PLANTSHOP_H

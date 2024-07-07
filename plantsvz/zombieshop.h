#ifndef ZOMBIESHOP_H
#define ZOMBIESHOP_H

#include <card.h>

class zombieshop
{
private:
    card *regular;
    card *bucketHead;
    card *leafHead;
    card *tall;
    card *astronaut;
    card *purpleHair;
    QGraphicsScene *scene;
public:
    zombieshop(QGraphicsScene *_scene);
};

#endif // ZOMBIESHOP_H

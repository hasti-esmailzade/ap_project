#ifndef CARD_H
#define CARD_H

#include <QGraphicsPixmapItem>
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsScene>
#include <plant.h>
#include <zombie.h>

class card : public QGraphicsPixmapItem
{
public:
    card(QGraphicsScene *_scene, QString _type);
    QString get_type();

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent *event) override;

private:
    bool IsAccessibale;
    QString type;
    QGraphicsScene *scene;
    QGraphicsPixmapItem *image;
    QPointF startPosition;
};

#endif // CARD_H


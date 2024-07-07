#ifndef BRAIN_H
#define BRAIN_H

#include <QLabel>
#include <QTimer>
#include <QRandomGenerator>
#include <QMouseEvent>
#include <QGraphicsPixmapItem>
#include <QFont>
#include <QGraphicsView>

class brain : public QGraphicsPixmapItem , public QObject
{
private:
    QLabel *scorebrainLabel;
    QTimer *ShowTimerbrain;
    QTimer *HideTimerbrain;
    int scorebrain=0;
    QGraphicsScene *p;
    QGraphicsView *v;
protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;;
public:
    brain(QGraphicsView *v);
public slots:
    void Showbrain();
    void Hidebrain();
};

#endif // BRAIN_H

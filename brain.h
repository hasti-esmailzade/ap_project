#ifndef BRAIN_H
#define BRAIN_H

#include <QLabel>
#include <QTimer>
#include <QRandomGenerator>
#include <QMouseEvent>
#include <QGraphicsPixmapItem>
#include <QFont>
#include <QGraphicsView>
#include <QGraphicsSceneMouseEvent>

class brain : public QGraphicsPixmapItem , public QObject
{
private:
    QLabel *scorebrainLabel;
    QTimer *ShowTimerbrain;
    QTimer *HideTimerbrain;
    int scorebrain= 1000;
    QGraphicsScene *p;
    QGraphicsView *v;
protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
public:
    brain(QGraphicsView *v);
    void collect();
    int Get_score();
    void Set_score(int);
    void Update_label();
public slots:
    void Showbrain();
    void Hidebrain();
};

#endif // BRAIN_H

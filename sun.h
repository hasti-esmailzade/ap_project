#ifndef SUN_H
#define SUN_H
#include <QLabel>
#include <QTimer>
#include <QRandomGenerator>
#include <QMouseEvent>
#include <QGraphicsPixmapItem>
#include <QFont>
#include <QGraphicsView>

class sun : public QGraphicsPixmapItem , public QObject
{
private:
    QLabel *scoreSunLabel;
    QTimer *ShowTimerSun;
    QTimer *HideTimerSun;
    int scoreSun= 800;
    QGraphicsScene *p;
    QGraphicsView *v;
protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
public:
    sun(QGraphicsView *v);
    void collect();
    int Get_Score();
    void Set_Score(int _score);
    void Update_Label();
public slots:
    void ShowSun();
    void HideSun();
};

#endif // SUN_H

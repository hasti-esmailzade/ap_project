#pragma once
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <array>
#include "brain.h"
#include "zombiecard.h"
#include "zombie.h"

class zombiescreen : public QGraphicsView {
    QGraphicsScene *board;
    brain *resource;
    std::array<zombieCard*,6> cards{};
    QGraphicsPixmapItem *preview = nullptr;
    int selected = -1;
    bool place(int index, QPointF point);
    void cancelDrag();
protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
public:
    explicit zombiescreen(QGraphicsScene *shared = nullptr, QWidget *parent = nullptr);
    int Round_X(int x);
    int Round_Y(int y);
    int score() const;
    void setScore(int value);
    QPointF cardPosition(int index) const;
    brain *resourceItem() const { return resource; }
};

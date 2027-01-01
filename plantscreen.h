#pragma once
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <array>
#include "sun.h"
#include "plantcard.h"
#include "plant.h"

class plantScreen : public QGraphicsView {
    QGraphicsScene *board;
    sun *resource;
    std::array<plantCard*,6> cards{};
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
    explicit plantScreen(QGraphicsScene *shared = nullptr, QWidget *parent = nullptr);
    int Round_X(int x);
    int Round_Y(int y);
    bool CheckFree(int x, int y);
    void MakeFull(int x, int y);
    int score() const;
    void setScore(int value);
    QPointF cardPosition(int index) const;
    sun *resourceItem() const { return resource; }
};

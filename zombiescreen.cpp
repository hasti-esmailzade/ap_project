#include "zombiescreen.h"
#include <QMouseEvent>
#include <QResizeEvent>
#include <QPen>
#include <QBrush>
zombiescreen::zombiescreen(QGraphicsScene *shared, QWidget *parent)
    : QGraphicsView(parent), board(shared ? shared : new QGraphicsScene(this)) {
    if (!board->property("initialized").toBool()) {
        board->setProperty("initialized", true);
        board->setSceneRect(-130,-85,1320,580);
        board->setBackgroundBrush(QColor("#263238"));
        auto *grid = board->addRect(90,5,940,408,QPen(QColor("#607d8b")),QBrush(QColor("#37474f")));
        grid->setZValue(-10);
        for (int x : {165,240,315,390,465,550,955}) board->addLine(x,5,x,413,QPen(QColor("#607d8b")))->setZValue(-9);
        for (int y : {38,106,179,260,340}) board->addLine(90,y,1030,y,QPen(QColor("#607d8b")))->setZValue(-9);
    }
    setScene(board);
    setSceneRect(board->sceneRect());
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setMouseTracking(true);
    viewport()->setMouseTracking(true);
    cards = {new RegularCard(), new LeafHeadCard(), new TallZombieCard(), new BucketHeadCard(), new AstronautCard(), new PurpleHairCard()};
    for (size_t i=0;i<cards.size();++i) {
        auto *card = cards[i];
        card->setScale(0.075);
        card->setPos(1080, -30 + int(i)*77);
        card->setZValue(10);
        board->addItem(card);
    }
    resource = new brain(this);
    resource->setZValue(20);
    board->addItem(resource);
    setMinimumSize(450,300);
    resize(1050,540);
    fitInView(board->sceneRect(), Qt::KeepAspectRatio);
}
void zombiescreen::resizeEvent(QResizeEvent *event) {
    QGraphicsView::resizeEvent(event);
    fitInView(board->sceneRect(), Qt::KeepAspectRatio);
}
int zombiescreen::score() const { return resource->Get_score(); }
void zombiescreen::setScore(int value) { resource->Set_score(qMax(0,value)); }
QPointF zombiescreen::cardPosition(int index) const { return cards.at(index)->sceneBoundingRect().center(); }
void zombiescreen::cancelDrag() {
    delete preview;
    preview = nullptr;
    selected = -1;
}
void zombiescreen::mousePressEvent(QMouseEvent *event) {
    if (board->property("finished").toBool() || event->button() != Qt::LeftButton) return;
    cancelDrag();
    const QPointF point = mapToScene(event->position().toPoint());
    if (resource->isVisible() && resource->contains(resource->mapFromScene(point))) {
        resource->collect();
        return;
    }
    for (size_t i=0;i<cards.size();++i) {
        if (cards[i]->contains(cards[i]->mapFromScene(point))) {
            selected = int(i);
            preview = new QGraphicsPixmapItem(cards[i]->pixmap());
            preview->setScale(0.075);
            preview->setPos(point);
            preview->setZValue(30);
            board->addItem(preview);
            return;
        }
    }
}
void zombiescreen::mouseMoveEvent(QMouseEvent *event) {
    if (preview) preview->setPos(mapToScene(event->position().toPoint()));
}
void zombiescreen::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() != Qt::LeftButton) return;
    if (selected >= 0) place(selected, mapToScene(event->position().toPoint()));
    cancelDrag();
}
bool zombiescreen::place(int index, QPointF point) {
    const int x = Round_X(qRound(point.x())), y = Round_Y(qRound(point.y()));
    static constexpr int costs[] = {100,150,150,200,200,800};
    if (board->property("finished").toBool() || index < 0 || index >= 6 || x < 0 || y < 0 || score() < costs[index]) return false;
    
    zombie *unit = nullptr;
    switch(index) {
    case 0: unit = new Regular_zombie(); break;
    case 1: unit = new LeafHead_zombie(); break;
    case 2: unit = new Tall_zombie(); break;
    case 3: unit = new BucketHead_zombie(); break;
    case 4: unit = new Astronaut_zombie(); break;
    case 5: unit = new PurpleHair_zombie(); break;

    }
    if (!unit) return false;
    unit->setScale(0.07);
    unit->setPos(x,y);
    board->addItem(unit);
    setScore(score() - costs[index]);
    return true;
}
int zombiescreen::Round_Y(int y)
{
    if(y > 5 && y < 38)
    {
        return 37;
    }
    else if (y >= 38 && y < 106){
        return 105;
    }
    else if(y >= 106 && y < 179){
        return 178;
    }
    else if( y>= 179 && y < 260){
        return 253;
    }
    else if( y >= 260 && y < 340){
        return 326;
    }
    else if( y >= 340 && y < 413){
        return 400;
    }
    else
        return -1;
}

int zombiescreen::Round_X(int x)
{
    if (x > 955 && x < 1025) {
        return 985;
    }
    else
        return -1;
}


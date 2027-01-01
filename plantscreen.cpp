#include "plantscreen.h"
#include <QMouseEvent>
#include <QResizeEvent>
#include <QPen>
#include <QBrush>
plantScreen::plantScreen(QGraphicsScene *shared, QWidget *parent)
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
    cards = {new PeashooterCard(), new Two_PeashooterCard(), new WalnutCard(), new BoomerangCard(), new JalapenoCard(), new Plum_MineCard()};
    for (size_t i=0;i<cards.size();++i) {
        auto *card = cards[i];
        card->setScale(0.075);
        card->setPos(-90, -30 + int(i)*77);
        card->setZValue(10);
        board->addItem(card);
    }
    resource = new sun(this);
    resource->setZValue(20);
    board->addItem(resource);
    setMinimumSize(450,300);
    resize(1050,540);
    fitInView(board->sceneRect(), Qt::KeepAspectRatio);
}
void plantScreen::resizeEvent(QResizeEvent *event) {
    QGraphicsView::resizeEvent(event);
    fitInView(board->sceneRect(), Qt::KeepAspectRatio);
}
int plantScreen::score() const { return resource->Get_Score(); }
void plantScreen::setScore(int value) { resource->Set_Score(qMax(0,value)); }
QPointF plantScreen::cardPosition(int index) const { return cards.at(index)->sceneBoundingRect().center(); }
void plantScreen::cancelDrag() {
    delete preview;
    preview = nullptr;
    selected = -1;
}
void plantScreen::mousePressEvent(QMouseEvent *event) {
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
void plantScreen::mouseMoveEvent(QMouseEvent *event) {
    if (preview) preview->setPos(mapToScene(event->position().toPoint()));
}
void plantScreen::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() != Qt::LeftButton) return;
    if (selected >= 0) place(selected, mapToScene(event->position().toPoint()));
    cancelDrag();
}
bool plantScreen::place(int index, QPointF point) {
    const int x = Round_X(qRound(point.x())), y = Round_Y(qRound(point.y()));
    static constexpr int costs[] = {50,100,100,125,150,175};
    if (board->property("finished").toBool() || index < 0 || index >= 6 || x < 0 || y < 0 || score() < costs[index]) return false;
    if (CheckFree(x,y)) return false;
    plant *unit = nullptr;
    switch(index) {
    case 0: unit = new Peashooter(); break;
    case 1: unit = new Two_Peashooter(); break;
    case 2: unit = new Walnut(); break;
    case 3: unit = new Boomerang(); break;
    case 4: unit = new Jalapeno(); break;
    case 5: unit = new Plum_Mine(); break;

    }
    if (!unit) return false;
    unit->setScale(0.07);
    unit->setPos(x,y);
    board->addItem(unit);
    if (auto *special = dynamic_cast<Jalapeno*>(unit)) QTimer::singleShot(150,special,&Jalapeno::Attack_Jalapeno);
    setScore(score() - costs[index]);
    return true;
}
int plantScreen::Round_X(int x)
{
    if(x > 90 && x <= 165){
        return 125;
    }
    else if(x > 165 && x<= 240 ){
        return 200;
    }
    else if(x > 240 && x<= 315 ){
        return 280;
    }
    else if(x > 315 && x<= 390 ){
        return 355;
    }
    else if(x > 390 && x<= 465 ){
        return 435;
    }
    else if(x > 465 && x<= 550 ){
        return 510;
    }
    else
        return -1;

}

int plantScreen::Round_Y(int y)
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

bool plantScreen::CheckFree(int x, int y) {
    if (Round_X(x) < 0 || Round_Y(y) < 0) return true;
    for (auto *item : board->items()) {
        if (auto *unit = dynamic_cast<plant*>(item); unit && unit->isVisible() &&
            qAbs(unit->x()-x)<1 && qAbs(unit->y()-y)<1) return true;
        if (item->data(99).toBool() && item->pos()==QPointF(x,y)) return true;
    }
    return false;
}
void plantScreen::MakeFull(int x, int y) {
    // Compatibility with old coursework API; actual occupancy follows living units.
    auto *marker = new QGraphicsRectItem();
    marker->setPos(x,y);
    marker->setData(99,true);
    board->addItem(marker);
}

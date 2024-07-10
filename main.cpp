#include "mainwindow.h"
#include <plantscreen.h>
#include <QApplication>
#include <zombiescreen.h>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    // MainWindow w;
    // w.show();
    plantScreen p;
    p.show();
    zombiescreen z;
    z.show();
    /*QGraphicsScene *s = new QGraphicsScene();
    Walnut *wn = new Walnut();
    wn->setPos(12,12);
    s->addItem(wn);
    QGraphicsView *v = new QGraphicsView();
    v->setScene(s);*/
    /*QGraphicsScene *scene =new QGraphicsScene();
    QGraphicsView * view = new QGraphicsView(scene);
    view->setBackgroundBrush(QColor(0, 0, 0));
    scene->setSceneRect(0,0,1080,502);
    view->setFixedSize(1090,1000);
    Walnut *wn = new Walnut();
    scene->addItem(wn);
    view->show();*/
    return a.exec();
}

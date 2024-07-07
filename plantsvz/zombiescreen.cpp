#include "zombiescreen.h"

zombiescreen::zombiescreen()
{
    scene = new QGraphicsScene(this);

    shop = new zombieshop(scene);

    QPixmap field(":/img/pictures/field.png");
    scene->addPixmap(field);

    setScene(scene);

    // Set the scene rectangle to match the image size
    scene->setSceneRect(250, 0 , field.width() * 0.55, field.height() * 0.55);

    // Fit the image in the center of the view
    fitInView(scene->sceneRect(), Qt::KeepAspectRatio);

    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff); // Disable horizontal scroll bar
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff); // Disable vertical scroll bar

    //setCentralWidget(view);
    resize(1535, 800);

    Brain = new brain(this);
    scene->addItem(Brain);

    show();
}

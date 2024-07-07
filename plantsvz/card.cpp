#include "card.h"
#include <QGraphicsView>
#include <QGraphicsScene>

card::card(QGraphicsScene *_scene, QString _type) : type(_type), scene(_scene)
{
    scene->addItem(this);
    setScale(0.1);
    if (type == "peashooter")
    {
        setPixmap(QPixmap(":/img/pictures/transparent plants/peashooter transparent.png"));
        setPos(-150,-200);
    }
    else if (type == "twoPeashooter")
    {
        setPixmap(QPixmap(":/img/pictures/transparent plants/two_peashooter_transparent.png"));
        setPos(-150,-100);
    }
    else if (type == "walnut")
    {
        setPixmap(QPixmap(":/img/pictures/transparent plants/walnut_transparent.png"));
        setPos(-150,0);
    }
    else if (type == "plumMine")
    {
        setPixmap(QPixmap(":/img/pictures/transparent plants/plum mine_transparent.png"));
        setPos(-150,100);
    }
    else if (type == "jalapeno")
    {
        setPixmap(QPixmap(":/img/pictures/transparent plants/jalapino_transparent.png"));
        setPos(-150,200);
    }
    else if (type == "boomerang")
    {
        setPixmap(QPixmap(":/img/pictures/transparent plants/boomrang_transparent.png"));
        setPos(-150,300);
        setScale(0.25);
    }
    else if (type == "regular")
    {
        setPixmap(QPixmap(":/img/pictures/transparent zombies/regular zombie_transparent.png"));
        setPos(1100,-200);
    }
    else if (type == "bucketHead")
    {
        setPixmap(QPixmap(":/img/pictures/transparent zombies/Bucket head zombie_trasparent.png"));
        setPos(1100,-100);
    }
    else if (type == "leafHead")
    {
        setPixmap(QPixmap(":/img/pictures/transparent zombies/leaf hair zombie_transparent.png"));
        setPos(1100,0);
    }
    else if (type == "tall")
    {
        setPixmap(QPixmap(":/img/pictures/transparent zombies/tall zombie_transparent.png"));
        setPos(1100,100);
    }
    else if (type == "astronaut")
    {
        setPixmap(QPixmap(":/img/pictures/transparent zombies/astronaut zombie_transparent.png"));
        setPos(1100,200);
    }
    else if (type == "purpleHair")
    {
        setPixmap(QPixmap(":/img/pictures/transparent zombies/purple hair zombie_transparent.png"));
        setPos(1100,300);
    }
}

QString card::get_type() { return type; }

void card::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
    {
        startPosition = event->pos();
        QPointF newPos = mapToScene(event->pos() - startPosition);
        image = new QGraphicsPixmapItem;
        image->setScale(0.1);
        if (type == "peashooter")
        {
            image->setPixmap(QPixmap(":/img/pictures/transparent plants/peashooter transparent.png"));
        }
        else if (type == "twoPeashooter")
        {
            image->setPixmap(QPixmap(":/img/pictures/transparent plants/two_peashooter_transparent.png"));
        }
        else if (type == "walnut")
        {
            image->setPixmap(QPixmap(":/img/pictures/transparent plants/walnut_transparent.png"));
        }
        else if (type == "plumMine")
        {
            image->setPixmap(QPixmap(":/img/pictures/transparent plants/plum mine_transparent.png"));
        }
        else if (type == "jalapeno")
        {
            image->setPixmap(QPixmap(":/img/pictures/transparent plants/jalapino_transparent.png"));
        }
        else if (type == "boomerang")
        {
            image->setPixmap(QPixmap(":/img/pictures/transparent plants/boomrang_transparent.png"));
            image->setScale(0.25);
        }
        else if (type == "regular")
        {
            image->setPixmap(QPixmap(":/img/pictures/transparent zombies/regular zombie_transparent.png"));
        }
        else if (type == "bucketHead")
        {
            image->setPixmap(QPixmap(":/img/pictures/transparent zombies/Bucket head zombie_trasparent.png"));
        }
        else if (type == "leafHead")
        {
            image->setPixmap(QPixmap(":/img/pictures/transparent zombies/leaf hair zombie_transparent.png"));
        }
        else if (type == "tall")
        {
            image->setPixmap(QPixmap(":/img/pictures/transparent zombies/tall zombie_transparent.png"));
        }
        else if (type == "astronaut")
        {
            image->setPixmap(QPixmap(":/img/pictures/transparent zombies/astronaut zombie_transparent.png"));
        }
        else if (type == "purpleHair")
        {
            image->setPixmap(QPixmap(":/img/pictures/transparent zombies/purple hair zombie_transparent.png"));
        }
        scene->addItem(image);
        image->setPos(newPos);
        image->show();
    }

}

void card::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
{
    if (event->buttons() & Qt::LeftButton) {
        QPointF newPos = mapToScene(event->pos() - startPosition);
        image->setPos(newPos);
    }
}

void card::mouseReleaseEvent(QGraphicsSceneMouseEvent *event)
{
    scene->removeItem(image);
    delete image;
    if (type == "peashooter")
    {
        Peashooter* peashooter= new Peashooter(event->scenePos());
        peashooter->setZValue(2);
        peashooter->setScale(0.07);
        scene->addItem(peashooter);
        peashooter->show();
        qDebug() << "Peashooter added at position:" << event->scenePos();
    }
    else if (type == "twoPeashooter")
    {
        Two_Peashooter* twoPeashooter= new Two_Peashooter;
        scene->addItem(twoPeashooter);
        twoPeashooter->setPos(event->pos());
        twoPeashooter->show();
    }
    else if (type == "walnut")
    {
        Walnut* walnut= new  Walnut;
        scene->addItem(walnut);
        walnut->setPos(event->pos());
        walnut->show();
    }
    else if (type == "plumMine")
    {
        Plum_Mine* plumMine= new  Plum_Mine;
        scene->addItem(plumMine);
        plumMine->setPos(event->pos());
        plumMine->show();
    }
    else if (type == "jalapeno")
    {
        Jalapeno* jalapeno= new Jalapeno;
        scene->addItem(jalapeno);
        jalapeno->setPos(event->pos());
        jalapeno->show();
    }
    else if (type == "boomerang")
    {
        Boomerang* boomerang= new Boomerang;
        scene->addItem(boomerang);
        boomerang->setScale(0.25);
        boomerang->setPos(event->pos());
        boomerang->show();
    }
    else if (type == "regular")
    {
        Regular_zombie *regular= new Regular_zombie;
        regular->setScale(0.07);
        scene->addItem(regular);
        regular->setPos(event->pos());
        regular->show();
    }
    else if (type == "bucketHead")
    {
        BucketHead_zombie *bucketHead= new BucketHead_zombie;
        bucketHead->setScale(0.07);
        scene->addItem(bucketHead);
        bucketHead->setPos(event->pos());
        bucketHead->show();
    }
    else if (type == "leafHead")
    {
        LeafHead_zombie *leafHead= new LeafHead_zombie;
        leafHead->setScale(0.07);
        scene->addItem(leafHead);
        leafHead->setPos(event->pos());
        leafHead->show();
    }
    else if (type == "tall")
    {
        Tall_zombie *tall= new Tall_zombie;
        tall->setScale(0.07);
        scene->addItem(tall);
        tall->setPos(event->pos());
        tall->show();
    }
    else if (type == "astronaut")
    {
        Astronaut_zombie *astronaut= new Astronaut_zombie;
        astronaut->setScale(0.07);
        scene->addItem(astronaut);
        astronaut->setPos(event->pos());
        astronaut->show();
    }
    else if (type == "purpleHair")
    {
        PurpleHair_zombie *purpleHair= new PurpleHair_zombie;
        purpleHair->setScale(0.07);
        scene->addItem(purpleHair);
        purpleHair->setPos(event->pos());
        purpleHair->show();
    }
    scene->update();
}


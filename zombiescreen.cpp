#include <QScopeGuard>
#include "zombiescreen.h"

zombiescreen::zombiescreen()
{
    scene = new QGraphicsScene(this);


    QPixmap field(":/img/pictures/field.png");
    scene->addPixmap(field);

    _regular = new RegularCard();
    _regular->setScale(0.11);
    _regular->setPos(1145,-207);
    scene->addItem(_regular);
    _regular->show();

    _leafhead = new LeafHeadCard();
    _leafhead->setScale(0.09);
    _leafhead->setPos(1145,-96);
    scene->addItem(_leafhead);
    _leafhead->show();

    _tall_z = new TallZombieCard();
    _tall_z->setScale(0.1);
    _tall_z->setPos(1145,5);
    scene->addItem(_tall_z);
    _tall_z->show();

    _bucket = new BucketHeadCard();
    _bucket->setScale(0.1);
    _bucket->setPos(1145,110);
    scene->addItem(_bucket);
    _bucket->show();

    _astronaut = new AstronautCard;
    _astronaut->setScale(0.1);
    _astronaut->setPos(1145,220);
    scene->addItem(_astronaut);
    _astronaut->show();

    _purple_z = new PurpleHairCard();
    _purple_z->setScale(0.1);
    _purple_z->setPos(1145,330);
    scene->addItem(_purple_z);
    _purple_z->show();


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


void zombiescreen::mousePressEvent(QMouseEvent *event)
{
    if (_regular->isUnderMouse()) {
        zombie_type = 1;
        dragged_regular = new RegularCard();
        dragged_regular->setScale(0.06);
        scene->addItem(dragged_regular);
        dragged_regular->setPos(event->pos());

    }
    else if(_leafhead->isUnderMouse()) {
        zombie_type = 2;
        dragged_leafhead = new LeafHeadCard();
        dragged_leafhead->setScale(0.06);
        scene->addItem(dragged_leafhead);
        dragged_leafhead->setPos(event->pos());
    }
    else if(_tall_z->isUnderMouse()) {
        zombie_type = 3;
        dragged_tall_z = new TallZombieCard();
        dragged_tall_z->setScale(0.06);
        scene->addItem(dragged_tall_z);
        dragged_tall_z->setPos(event->pos());
    }
    else if(_bucket->isUnderMouse()) {
        zombie_type = 4;
        dragged_bucket = new BucketHeadCard();
        dragged_bucket->setScale(0.06);
        scene->addItem(dragged_bucket);
        dragged_bucket->setPos(event->pos());
    }
    else if (_astronaut->isUnderMouse()) {
        zombie_type = 5;
        dragged_astronaut = new AstronautCard();
        dragged_astronaut->setScale(0.06);
        scene->addItem(dragged_astronaut);
        dragged_astronaut->setPos(event->pos());
    }
    else if (_purple_z->isUnderMouse()) {
        zombie_type = 6;
        dragged_purple =  new PurpleHairCard();
        dragged_purple->setScale(0.06);
        scene->addItem(dragged_purple);
        dragged_purple->setPos(event->pos());
    }

}

void zombiescreen::mouseMoveEvent(QMouseEvent *event)
{
    if(zombie_type == 1) {
        dragged_regular->setPos(event->pos());
    }
    else if( zombie_type== 2) {
        dragged_leafhead->setPos(event->pos());
    }
    else if( zombie_type == 3) {
        dragged_tall_z->setPos(event->pos());
    }
    else if( zombie_type == 4){
        dragged_bucket->setPos(event->pos());
    }
    else if( zombie_type == 5) {
        dragged_astronaut->setPos(event->pos());
    }
    else if(zombie_type == 6) {
        dragged_purple->setPos(event->pos());
    }
}

void zombiescreen::mouseReleaseEvent(QMouseEvent *event)
{
    if (zombie_type == 0) return;
    auto reset = qScopeGuard([this] { zombie_type = 0; });
    int x_zombie = Round_X(event->pos().x());
    int y_zombie = Round_Y(event->pos().y());
    if( x_zombie < 0 || y_zombie < 0){
        if ( zombie_type == 1) {
            dragged_regular->hide();
            //delete dragged_regular;
            return;
        }
        else if ( zombie_type == 2 ) {
            dragged_leafhead->hide();
            //delete dragged_leafhead;
            return;
        }
        else if( zombie_type == 3) {
            dragged_tall_z->hide();
            //delete dragged_tall_z;
            return;
        }
        else if(zombie_type == 4) {
            dragged_bucket->hide();
            //delete dragged_bucket;
            return;
        }
        else if ( zombie_type == 5) {
            dragged_astronaut->hide();
            //delete dragged_astronaut;
            return;
        }
        else if( zombie_type == 6) {
            dragged_purple->hide();
            //delete dragged_purple;
            return;
        }

    }
    else if(x_zombie > 0 && y_zombie > 0){
        if ( zombie_type == 1 && Brain->Get_score() < 100) {
            dragged_regular->hide();
            //delete dragged_regular;
            return;
        }
        else if ( zombie_type == 2 && Brain->Get_score() < 150) {
            dragged_leafhead->hide();
            //delete dragged_leafhead;
            return;
        }
        else if( zombie_type == 3 && Brain->Get_score() < 150) {
            dragged_tall_z->hide();
            //delete dragged_tall_z;
            return;
        }
        else if(zombie_type == 4 && Brain->Get_score() < 200 ) {
            dragged_bucket->hide();
            //delete dragged_bucket;
            return;
        }
        else if ( zombie_type == 5 && Brain->Get_score() < 200) {
            dragged_astronaut->hide();
            //delete dragged_astronaut;
            return;
        }
        else if( zombie_type == 6 && Brain->Get_score() < 800) {
            dragged_purple->hide();
            //delete dragged_purple;
            return;
        }
    }

    if (zombie_type == 1 ) {
        dragged_regular->hide();
        Regular_zombie *regular_z = new Regular_zombie();
        regular_z->setScale(0.065);
        scene->addItem(regular_z);
        regular_z->setPos(QPoint(x_zombie,y_zombie));
        qDebug() << "added to" << event->pos();
        Brain->Set_score(Brain->Get_score()-100);
        return;
    }
    else if( zombie_type == 2) {
        dragged_leafhead->hide();
        LeafHead_zombie *leaf_head = new LeafHead_zombie();
        leaf_head->setScale(0.065);
        scene->addItem(leaf_head);
        leaf_head->setPos(QPoint(x_zombie,y_zombie));
        Brain->Set_score(Brain->Get_score()-150);
        return;
    }
    else if ( zombie_type == 3 ) {
        dragged_tall_z->hide();
        Tall_zombie *tall_zombie = new Tall_zombie();
        tall_zombie->setScale(0.067);
        scene->addItem(tall_zombie);
        tall_zombie->setPos(QPoint(x_zombie,y_zombie));
        Brain->Set_score(Brain->Get_score()-150);
        return;
    }
    else if( zombie_type == 4) {
        dragged_bucket->hide();
        BucketHead_zombie *bucket_head = new BucketHead_zombie();
        bucket_head->setScale(0.065);
        scene->addItem(bucket_head);
        bucket_head->setPos(QPoint(x_zombie,y_zombie));
        Brain->Set_score(Brain->Get_score()-200);
        return;
    }
    else if ( zombie_type == 5) {
        dragged_astronaut->hide();
        Astronaut_zombie *astron = new Astronaut_zombie();
        astron->setScale(0.065);
        scene->addItem(astron);
        astron->setPos(QPoint(x_zombie,y_zombie));
        Brain->Set_score(Brain->Get_score()-200);
        return;
    }
    else if ( zombie_type == 6 ){
        dragged_purple->hide();
        PurpleHair_zombie *purple_hair = new PurpleHair_zombie();
        purple_hair->setScale(0.065);
        scene->addItem(purple_hair);
        purple_hair->setPos(QPoint(x_zombie,y_zombie));
        Brain->Set_score(Brain->Get_score()-200);
        return;
    }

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


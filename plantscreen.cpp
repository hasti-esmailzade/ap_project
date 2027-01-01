#include <QScopeGuard>
#include "plantscreen.h"
#include "plant.h"
#include <QDebug>

plantScreen::plantScreen()
{
    for(int i =0 ; i< 6; i++){
        for(int j =0 ; j< 6 ; j++){
            IsFree[i][j] = false;
        }
    }
    scene = new QGraphicsScene(this);




    QPixmap field(":/img/pictures/field.png");
    scene->addPixmap(field);

    r = new Regular_zombie();
    r->setScale(0.07);
    r->setPos(900,37);
    r->show();
    scene->addItem(r);

    t = new Tall_zombie();
    t->setScale(0.07);
    t->setPos(900,178);
    t->show();
    scene->addItem(t);


    _peashooter= new PeashooterCard();
    scene->addItem(_peashooter);
    _peashooter->setPos(-150,-200);
    _peashooter->setScale(0.1);
    _peashooter->show();

    _two_peashooter= new Two_PeashooterCard();
    scene->addItem(_two_peashooter);
    _two_peashooter->setPos(-150,-100);
    _two_peashooter->setScale(0.1);
    _two_peashooter->show();

    _walnut= new WalnutCard();
    scene->addItem(_walnut);
    _walnut->setPos(-130,0);
    _walnut->setScale(0.1);
    _walnut->show();


    _boomerang = new BoomerangCard();
    scene->addItem(_boomerang);
    _boomerang->setPos(-145,100);
    _boomerang->setScale(0.32);
    _boomerang->show();

    _jalapeno = new JalapenoCard();
    scene->addItem(_jalapeno);
    _jalapeno->setPos(-150,200);
    _jalapeno->setScale(0.1);
    _jalapeno->show();

    _plum_mine = new Plum_MineCard();
    scene->addItem(_plum_mine);
    _plum_mine->setPos(-150,300);
    _plum_mine->setScale(.1);
    _plum_mine->show();



    setScene(scene);


    scene->setSceneRect(250, 0 , field.width() * 0.55, field.height() * 0.55);
    fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    resize(1535, 800);

    Sun = new sun(this);
    scene->addItem(Sun);

    show();
}


void plantScreen::mousePressEvent(QMouseEvent *event)
{
    if (_peashooter->isUnderMouse()) {
        plant_type = 1;
        dragged_peashooter = new PeashooterCard();
        dragged_peashooter->setScale(0.07);
        scene->addItem(dragged_peashooter);
        dragged_peashooter->setPos(event->pos());
        qDebug() << "Peashooter clicked and dragged.";
    }
    else if(_two_peashooter->isUnderMouse()) {
        plant_type = 2;
        dragged_two_peashooter = new Two_PeashooterCard();
        dragged_two_peashooter->setScale(0.07);
        scene->addItem(dragged_two_peashooter);
        dragged_two_peashooter->setPos(event->pos());
    }
    else if(_walnut->isUnderMouse()) {
        plant_type = 3;
        dragged_walnut = new WalnutCard();
        dragged_walnut->setScale(0.07);
        scene->addItem(dragged_walnut);
        dragged_walnut->setPos(event->pos());
    }
    else if(_boomerang->isUnderMouse()) {
        plant_type = 4;
        dragged_boomerang = new BoomerangCard();
        dragged_boomerang->setScale(0.22);
        scene->addItem(dragged_boomerang);
        dragged_boomerang->setPos(event->pos());
    }
    else if(_jalapeno->isUnderMouse()) {
        plant_type = 5;
        dragged_jalapeno = new JalapenoCard();
        dragged_jalapeno->setScale(0.07);
        scene->addItem(dragged_jalapeno);
        dragged_jalapeno->setPos(event->pos());
    }
    else if(_plum_mine->isUnderMouse()) {
        plant_type = 6;
        dragged_plum_mine = new Plum_MineCard();
        dragged_plum_mine->setScale(0.07);
        scene->addItem(dragged_plum_mine);
        dragged_plum_mine->setPos(event->pos());
    }
}

void plantScreen::mouseMoveEvent(QMouseEvent *event)
{
    if (plant_type == 1) {
        dragged_peashooter->setPos(event->pos());
    }
    else if(plant_type == 2) {
        dragged_two_peashooter->setPos(event->pos());
    }
    else if(plant_type == 3) {
        dragged_walnut->setPos(event->pos());
    }
    else if(plant_type == 4) {
        dragged_boomerang->setPos(event->pos());
    }
    else if(plant_type == 5) {
        dragged_jalapeno->setPos(event->pos());
    }
    else if( plant_type == 6) {
        dragged_plum_mine->setPos(event->pos());
    }
}

void plantScreen::mouseReleaseEvent(QMouseEvent *event)
{
    if (plant_type == 0) return;
    auto reset = qScopeGuard([this] { plant_type = 0; });
    int x_plant = Round_X(event->pos().x());
    int y_plant = Round_Y(event->pos().y());
    if(x_plant < 0 || y_plant < 0 ){
        qDebug() << "invaliddddddddddddddddddddddddd \n";
        if(plant_type == 1) {
            dragged_peashooter->hide();
            //delete dragged_peashooter;
            return;
        }
        else if(plant_type == 2) {
            dragged_two_peashooter->hide();
            //delete dragged_two_peashooter;
            return;
        }
        else if(plant_type == 3) {
            dragged_walnut->hide();
            //delete dragged_walnut;
            return;
        }
        else if(plant_type == 4) {
            dragged_boomerang->hide();
            //delete dragged_boomerang;
            return;
        }
        else if(plant_type == 5) {
            dragged_jalapeno->hide();
            ////delete dragged_jalapeno;
            return;
        }
        else if(plant_type == 6) {
            dragged_plum_mine->hide();
            delete dragged_plum_mine;
            return;
        }


    }
    else if(CheckFree(x_plant,y_plant)){
        qDebug() << "invaliddddddddd \n";
        if(plant_type == 1){
            dragged_peashooter->hide();
            //delete dragged_peashooter;
            return;
        }
        else if(plant_type == 2){
            dragged_two_peashooter->hide();
            //delete dragged_two_peashooter;
            return;
        }
        else if(plant_type == 3){
            dragged_walnut->hide();
            //delete dragged_walnut;
            return;
        }
        else if(plant_type == 4){
            dragged_boomerang->hide();
            //delete dragged_boomerang;
            return;
        }
        else if(plant_type == 5){
            dragged_jalapeno->hide();
            //delete dragged_jalapeno;
            return;
        }
        else if(plant_type == 6) {
            dragged_plum_mine->hide();
            //delete dragged_plum_mine;
            return;
        }
    }

    if(plant_type == 1 && Sun->Get_Score() < 50){
        dragged_peashooter->hide();
        //delete dragged_peashooter;
        return;
    }
    else if(plant_type == 2 && Sun->Get_Score() < 100 ){
        dragged_two_peashooter->hide();
        //delete dragged_two_peashooter;
        return;
    }
    else if(plant_type == 3 && Sun->Get_Score() < 100){
        dragged_walnut->hide();
        //delete dragged_walnut;
        return;
    }
    else if(plant_type == 4 && Sun->Get_Score() < 125){
        dragged_boomerang->hide();
        //delete dragged_boomerang;
        return;
    }
    else if(plant_type == 5 && Sun->Get_Score() < 150){
        dragged_jalapeno->hide();
        //delete dragged_jalapeno;
        return;
    }
    else if(plant_type == 6 && Sun->Get_Score() < 175) {
        dragged_plum_mine->hide();
        //delete dragged_plum_mine;
        return;
    }

    else{
        MakeFull(x_plant,y_plant);

        if (plant_type==1)  {
            dragged_peashooter->hide();
            Peashooter *p_shooter = new Peashooter();
            p_shooter->setScale(0.07);
            p_shooter->setPos(QPoint(x_plant,y_plant));
            scene->addItem(p_shooter);
            Sun->Set_Score(Sun->Get_Score() - 50);
            return;
        }
        else if(plant_type == 2){
            dragged_two_peashooter->hide();
            Two_Peashooter *t_p_shooter = new Two_Peashooter();
            t_p_shooter->setScale(0.07);
            t_p_shooter->setPos(QPoint(x_plant,y_plant));
            scene->addItem(t_p_shooter);
            //delete dragged_two_peashooter;
            Sun->Set_Score(Sun->Get_Score() - 100);
            return;
        }
        else if(plant_type == 3){
            dragged_walnut->hide();
            Walnut  *w_nut = new Walnut();
            w_nut->setScale(0.07);
            w_nut->setPos(QPoint(x_plant,y_plant));
            scene->addItem(w_nut);
            //delete dragged_walnut;
            Sun->Set_Score(Sun->Get_Score() - 100);
            return;
        }
        else if(plant_type == 4){
            dragged_boomerang->hide();
            Boomerang *_bmrng = new Boomerang();
            _bmrng->setScale(0.22);
            _bmrng->setPos(QPoint(x_plant,y_plant));
            scene->addItem(_bmrng);
            //delete dragged_boomerang;
            Sun->Set_Score(Sun->Get_Score() - 125);
            return;
        }
        else if(plant_type == 5) {
            dragged_jalapeno->hide();
            Jalapeno *_jlpn = new Jalapeno();
            _jlpn->setScale(0.07);
            _jlpn->setPos(QPoint(x_plant,y_plant));
            scene->addItem(_jlpn);
            //delete dragged_jalapeno;
            Sun->Set_Score(Sun->Get_Score() - 150);
            return;
        }
        else if(plant_type == 6){
            dragged_plum_mine->hide();
            Plum_Mine *_plm_mine = new Plum_Mine();
            _plm_mine->setScale(0.07);
            _plm_mine->setPos(QPoint(x_plant,y_plant));
            scene->addItem(_plm_mine);
            //delete dragged_plum_mine;
            Sun->Set_Score(Sun->Get_Score() - 175);
            return;
        }
    }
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

bool plantScreen::CheckFree(int x, int y)
{
    if (x == 125 && y == 37){ return IsFree[0][0]; }
    else if (x == 200 && y == 37) { return IsFree[0][1];}
    else if (x == 280 && y == 37) { return IsFree[0][2];}
    else if (x == 355 && y == 37) { return IsFree[0][3];}
    else if (x == 435 && y == 37) { return IsFree[0][4];}
    else if (x == 510 && y == 37) { return IsFree[0][5];}
    else if (x == 125 && y == 105){ return IsFree[1][0]; }
    else if (x == 200 && y == 105) { return IsFree[1][1];}
    else if (x == 280 && y == 105) { return IsFree[1][2];}
    else if (x == 355 && y == 105) { return IsFree[1][3];}
    else if (x == 435 && y == 105) { return IsFree[1][4];}
    else if (x == 510 && y == 105){return IsFree[1][5];}
    else if (x == 125 && y == 178){ return IsFree[2][0]; }
    else if (x == 200 && y == 178) { return IsFree[2][1];}
    else if (x == 280 && y == 178) { return IsFree[2][2];}
    else if (x == 355 && y == 178) { return IsFree[2][3];}
    else if (x == 435 && y == 178) { return IsFree[2][4];}
    else if (x == 510 && y == 178) { return IsFree[2][5];}
    else if (x == 125 && y == 253){ return IsFree[3][0]; }
    else if (x == 200 && y == 253) { return IsFree[3][1];}
    else if (x == 280 && y == 253) { return IsFree[3][2];}
    else if (x == 355 && y == 253) { return IsFree[3][3];}
    else if (x == 435 && y == 253) { return IsFree[3][4];}
    else if (x == 510 && y == 253) { return IsFree[3][5];}
    else if (x == 125 && y == 326){ return IsFree[4][0]; }
    else if (x == 200 && y == 326) { return IsFree[4][1];}
    else if (x == 280 && y == 326) { return IsFree[4][2];}
    else if (x == 355 && y == 326) { return IsFree[4][3];}
    else if (x == 435 && y == 326) { return IsFree[4][4];}
    else if (x == 510 && y == 326) { return IsFree[4][5];}
    else if (x == 125 && y == 400){ return IsFree[5][0]; }
    else if (x == 200 && y == 400) { return IsFree[5][1];}
    else if (x == 280 && y == 400) { return IsFree[5][2];}
    else if (x == 355 && y == 400) { return IsFree[5][3];}
    else if (x == 435 && y == 400) { return IsFree[5][4];}
    else if (x == 510 && y == 400) { return IsFree[5][5];}
    return true; // invalid position
}

void plantScreen::MakeFull(int x, int y)
{
    if (x == 125 && y == 37){ IsFree[0][0] = true; }
    else if (x == 200 && y == 37) {  IsFree[0][1] = true;}
    else if (x == 280 && y == 37) {  IsFree[0][2] = true;}
    else if (x == 355 && y == 37) {  IsFree[0][3] = true;}
    else if (x == 435 && y == 37) {  IsFree[0][4] = true;}
    else if (x == 510 && y == 37) {  IsFree[0][5] = true;}
    else if (x == 125 && y == 105){  IsFree[1][0] = true; }
    else if (x == 200 && y == 105) {  IsFree[1][1] = true;}
    else if (x == 280 && y == 105) {  IsFree[1][2] = true;}
    else if (x == 355 && y == 105) {  IsFree[1][3] = true;}
    else if (x == 435 && y == 105) {  IsFree[1][4] = true;}
    else if (x == 510 && y == 105){ IsFree[1][5] = true;}
    else if (x == 125 && y == 178){  IsFree[2][0] = true; }
    else if (x == 200 && y == 178) {  IsFree[2][1] = true;}
    else if (x == 280 && y == 178) {  IsFree[2][2] = true;}
    else if (x == 355 && y == 178) {  IsFree[2][3] = true;}
    else if (x == 435 && y == 178) {  IsFree[2][4] = true;}
    else if (x == 510 && y == 178) {  IsFree[2][5] = true;}
    else if (x == 125 && y == 253){  IsFree[3][0] = true; }
    else if (x == 200 && y == 253) {  IsFree[3][1] = true;}
    else if (x == 280 && y == 253) {  IsFree[3][2] = true;}
    else if (x == 355 && y == 253) {  IsFree[3][3] = true;}
    else if (x == 435 && y == 253) {  IsFree[3][4] = true;}
    else if (x == 510 && y == 253) {  IsFree[3][5] = true;}
    else if (x == 125 && y == 326){  IsFree[4][0] = true; }
    else if (x == 200 && y == 326) {  IsFree[4][1] = true;}
    else if (x == 280 && y == 326) {  IsFree[4][2] = true;}
    else if (x == 355 && y == 326) {  IsFree[4][3] = true;}
    else if (x == 435 && y == 326) {  IsFree[4][4] = true;}
    else if (x == 510 && y == 326) {  IsFree[4][5] = true;}
    else if (x == 125 && y == 400){  IsFree[5][0] = true; }
    else if (x == 200 && y == 400) {  IsFree[5][1] = true;}
    else if (x == 280 && y == 400) {  IsFree[5][2] = true;}
    else if (x == 355 && y == 400) {  IsFree[5][3] = true;}
    else if (x == 435 && y == 400) {  IsFree[5][4] = true;}
    else if (x == 510 && y == 400) {  IsFree[5][5] = true;}
}

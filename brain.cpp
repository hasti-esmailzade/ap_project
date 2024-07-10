#include "brain.h"

brain::brain(QGraphicsView *v): v(v)
{
    setPixmap(QPixmap(":/img/pictures/Brain.png"));
    setScale(0.2);

    ShowTimerbrain = new QTimer(this);
    HideTimerbrain = new QTimer(this);

    connect(ShowTimerbrain, &QTimer::timeout, this, &brain::Showbrain);
    connect(HideTimerbrain, &QTimer::timeout, this, &brain::Hidebrain);

    scorebrainLabel =new QLabel(v);
    QFont font("Simplified Arabic Fixed",16);
    scorebrainLabel->setText(QString("brains : "));
    scorebrainLabel->setFont(font);
    scorebrainLabel->setAlignment(Qt::AlignCenter);
    scorebrainLabel->setStyleSheet("background-color: rgb(80, 122, 68);");
    scorebrainLabel->setFixedSize(150,40);
    scorebrainLabel->move(185, 200);
    scorebrainLabel->show();

    // Start the show timer
    ShowTimerbrain->start(5000);
}

int brain::Get_score()
{
    return scorebrain;
}

void brain::Set_score(int _brain)
{
    scorebrain = _brain;
    this->Update_label();
}

void brain::Update_label()
{
    scorebrainLabel->setText("brain: " + QString::number(scorebrain));
}

void brain::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if (this->isVisible()) {
        scorebrain += 25;
        scorebrainLabel->setText("brain: " + QString::number(scorebrain));
        this->hide();
        HideTimerbrain->stop();
    }
}

void brain::Showbrain()
{

    int x = QRandomGenerator::global()->bounded(580, 950);
    int y = QRandomGenerator::global()->bounded(37,443);

    // Set position
    this->setPos(x, y);

    // Show the brain
    this->show();

    // Start the hide timer
    HideTimerbrain->start(5000);
}

void brain::Hidebrain()
{
    this->hide();
}

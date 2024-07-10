#include "sun.h"

sun::sun(QGraphicsView *v)
    : v(v)
{
    setPixmap(QPixmap(":/img/pictures/sun.png"));
    setScale(0.08);

    ShowTimerSun = new QTimer(this);
    HideTimerSun = new QTimer(this);

    connect(ShowTimerSun, &QTimer::timeout, this, &sun::ShowSun);
    connect(HideTimerSun, &QTimer::timeout, this, &sun::HideSun);
    scoreSunLabel =new QLabel(v);
    QFont font("Simplified Arabic Fixed",16);
    scoreSunLabel->setText(QString("Suns : "));
    scoreSunLabel->setFont(font);
    scoreSunLabel->setAlignment(Qt::AlignCenter);
    scoreSunLabel->setStyleSheet("background-color: rgb(80, 122, 68);");
    scoreSunLabel->setFixedSize(150,40);
    scoreSunLabel->move(185, 200);
    scoreSunLabel->show();

    // Start the show timer
    ShowTimerSun->start(5000);
}

int sun::Get_Score()
{
    return scoreSun;
}

void sun::Set_Score(int _score)
{
    scoreSun = _score;
    Update_Label();
}

void sun::Update_Label()
{
    scoreSunLabel->setText("Sun: " + QString::number(scoreSun));
}

void sun::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if (this->isVisible()) {
        scoreSun += 25;
        scoreSunLabel->setText("Sun: " + QString::number(scoreSun));
        this->hide();
        HideTimerSun->stop();
    }
}

void sun::ShowSun()
{

    int x = QRandomGenerator::global()->bounded(117, 580);
    int y = QRandomGenerator::global()->bounded(37,445);

    // Set position
    this->setPos(x, y);

    // Show the brain
    this->show();

    // Start the hide timer
    HideTimerSun->start(5000);
}

void sun::HideSun()
{
    this->hide();
}

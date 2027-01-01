#pragma once
#include <QWidget>
#include <QElapsedTimer>
#include <QTimer>
#include <QLabel>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include "plantscreen.h"
#include "zombiescreen.h"

// Local-only round coordinator. Both roles operate on exactly one scene.
class LocalSession : public QWidget {
    QGraphicsScene *board = nullptr;
    plantScreen *left = nullptr;
    zombiescreen *right = nullptr;
    QHBoxLayout *views;
    QLabel *status;
    QPushButton *restart;
    QTimer ticker;
    QElapsedTimer clock;
    int durationMs;
    bool finished = false;
    QString result;
    void tick() {
        if (finished) return;
        if (board->property("breached").toBool()) finish("Attacker wins");
        else if (clock.elapsed() >= durationMs) finish("Defender wins");
        else {
            int seconds = (durationMs-int(clock.elapsed())+999)/1000;
            status->setText(QString("Time remaining %1:%2").arg(seconds/60).arg(seconds%60,2,10,QChar('0')));
        }
    }
    void finish(const QString &message) {
        finished = true; result = message; status->setText(message);
        board->setProperty("finished",true);
        ticker.stop();
        for(auto *item: board->items())
            if(auto *object=dynamic_cast<QObject*>(item))
                for(auto *timer:object->findChildren<QTimer*>()) timer->stop();
        left->setEnabled(false);right->setEnabled(false);
        restart->setEnabled(true);
    }
public:
    explicit LocalSession(int milliseconds=210000, QWidget *parent=nullptr)
        : QWidget(parent),durationMs(milliseconds) {
        auto *main = new QVBoxLayout(this);
        auto *bar=new QHBoxLayout;
        status=new QLabel;
        restart=new QPushButton("New round");
        bar->addWidget(status);bar->addStretch();bar->addWidget(restart);
        main->addLayout(bar);
        views=new QHBoxLayout;
        main->addLayout(views);
        connect(&ticker,&QTimer::timeout,this,[this]{tick();});
        connect(restart,&QPushButton::clicked,this,[this]{startRound();});
        setWindowTitle("Local two-player grid session");
        resize(1500,650);
        startRound();
    }
    void startRound() {
        ticker.stop();
        delete left; left=nullptr;
        delete right; right=nullptr;
        delete board;
        board=new QGraphicsScene(this);
        left=new plantScreen(board,this);
        right=new zombiescreen(board,this);
        views->addWidget(left);views->addWidget(right);
        finished=false;result.clear();
        restart->setEnabled(false);
        clock.restart();
        tick();
        ticker.start(30);
    }
    bool isFinished() const {return finished;}
    QString winner() const {return result;}
    QGraphicsScene *sharedScene() const {return board;}
    plantScreen *defenderView() const {return left;}
    zombiescreen *attackerView() const {return right;}
    ~LocalSession() override {
        ticker.stop();
        delete left; delete right; delete board;
    }
};

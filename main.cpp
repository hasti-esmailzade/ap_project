#include <QApplication>
#include <QTimer>
#include <QDirIterator>
#include <QDebug>
#include <QTemporaryDir>
#include <QDir>
#include <QFile>
#include <QPushButton>
#include <QMouseEvent>
#include <QEventLoop>
#include <QHBoxLayout>
#include "local_session.h"
#include "game_menu.h"
#include "bullet.h"
#include <QCryptographicHash>
#include "signup.h"
#include "logpage.h"
#include "first_page.h"
#include "plantscreen.h"
#include "zombiescreen.h"
#include "person.h"

static void mouse(QGraphicsView &view, QEvent::Type type, QPointF scenePoint) {
    const QPoint p = view.mapFromScene(scenePoint);
    const auto button = type == QEvent::MouseMove ? Qt::NoButton : Qt::LeftButton;
    const auto held = type == QEvent::MouseButtonRelease ? Qt::NoButton : Qt::LeftButton;
    QMouseEvent ev(type, QPointF(p), QPointF(view.viewport()->mapToGlobal(p)), button, held, Qt::NoModifier);
    QApplication::sendEvent(view.viewport(), &ev);
}
static void drag(QGraphicsView &view, QPointF from, QPointF to) {
    mouse(view,QEvent::MouseButtonPress,from);
    mouse(view,QEvent::MouseMove,to);
    mouse(view,QEvent::MouseButtonRelease,to);
}
template<class T> static int visibleCount(QGraphicsScene &board) {
    int count=0;
    for (auto *item:board.items()) if (dynamic_cast<T*>(item) && item->isVisible()) ++count;
    return count;
}
static bool interactionTests() {
    QWidget window;
    QGraphicsScene board(&window);
    auto *layout = new QHBoxLayout(&window);
    auto *p = new plantScreen(&board,&window);
    auto *z = new zombiescreen(&board,&window);
    layout->addWidget(p);layout->addWidget(z);
    window.resize(1500,650);window.show();QApplication::processEvents();
    int passed=0;
    auto check=[&](bool ok,const char *name) {
        if (ok) { ++passed; qInfo()<<"PASS:"<<name; }
        else qCritical()<<"FAIL:"<<name;
        return ok;
    };
    if (!check(p->scene()==z->scene(),"both player views share the same authoritative scene")) return false;
    p->setScore(1000);z->setScore(2000);
    const QPointF squares[]={{125,105},{200,105},{280,105},{355,105},{435,105},{510,105}};
    const int pcost[]={50,100,100,125,150,175};
    int budget=p->score();
    for(int i=0;i<6;++i) {
        drag(*p,p->cardPosition(i),squares[i]);budget-=pcost[i];
        if(!check(p->score()==budget && visibleCount<plant>(board)==i+1,"plant drag and exact cost")) return false;
    }
    int n=visibleCount<plant>(board);
    drag(*p,p->cardPosition(0),squares[0]);
    if(!check(p->score()==budget&&visibleCount<plant>(board)==n,"occupied tile rejected"))return false;
    drag(*p,p->cardPosition(0),QPointF(-50,-50));
    if(!check(p->score()==budget&&visibleCount<plant>(board)==n,"invalid drop rejected"))return false;
    p->setScore(0);drag(*p,p->cardPosition(0),QPointF(125,178));
    if(!check(p->score()==0&&visibleCount<plant>(board)==n,"insufficient funds rejected"))return false;
    p->setScore(50);drag(*p,p->cardPosition(0),QPointF(125,178));
    if(!check(p->score()==0&&visibleCount<plant>(board)==n+1,"retry succeeds after rejected drop"))return false;
    const int zcost[]={100,150,150,200,200,800};const int rows[]={37,105,178,253,326,400};
    budget=z->score();
    for(int i=0;i<6;++i) {
        drag(*z,z->cardPosition(i),QPointF(985,rows[i]));budget-=zcost[i];
        if(!check(z->score()==budget && visibleCount<zombie>(board)==i+1,"opponent drag and exact cost"))return false;
    }
    drag(*z,z->cardPosition(0),QPointF(500,105));
    if(!check(z->score()==budget&&visibleCount<zombie>(board)==6,"opponent invalid spawn rejected"))return false;
    z->setScore(0);drag(*z,z->cardPosition(0),QPointF(985,37));
    if(!check(z->score()==0&&visibleCount<zombie>(board)==6,"opponent insufficient funds rejected"))return false;
    // Opponent view cannot select another side's card or collect its tokens.
    p->setScore(100);z->setScore(100);
    drag(*z,p->cardPosition(0),QPointF(125,253));
    if(!check(p->score()==100&&z->score()==100&&visibleCount<plant>(board)==n+1,"opponent card input isolated"))return false;
    p->resourceItem()->ShowSun();p->resourceItem()->setPos(600,45);
    QPointF token=p->resourceItem()->sceneBoundingRect().center();
    mouse(*z,QEvent::MouseButtonPress,token);mouse(*z,QEvent::MouseButtonRelease,token);
    if(!check(p->score()==100&&p->resourceItem()->isVisible(),"opponent cannot collect local token"))return false;
    mouse(*p,QEvent::MouseButtonPress,token);mouse(*p,QEvent::MouseButtonRelease,token);
    if(!check(p->score()==125&&!p->resourceItem()->isVisible(),"local token collected once"))return false;
    mouse(*p,QEvent::MouseButtonPress,token);mouse(*p,QEvent::MouseButtonRelease,token);
    if(!check(p->score()==125,"hidden token cannot be collected again"))return false;
    z->resourceItem()->Showbrain();z->resourceItem()->setPos(700,250);
    token=z->resourceItem()->sceneBoundingRect().center();
    mouse(*z,QEvent::MouseButtonPress,token);mouse(*z,QEvent::MouseButtonRelease,token);
    if(!check(z->score()==125&&!z->resourceItem()->isVisible(),"opponent token collected"))return false;
    // Actual entity combat on the common scene.
    Walnut *wall=nullptr;Regular_zombie *attacker=nullptr;
    for(auto *item:board.items()) {
        if(auto *w=dynamic_cast<Walnut*>(item))wall=w;
        if(auto *r=dynamic_cast<Regular_zombie*>(item))attacker=r;
    }
    if(!wall||!attacker)return false;
    attacker->setPos(wall->pos());int health=wall->get_Health();
    attacker->moveLeft();
    if(!check(wall->get_Health()<health,"opponent damages defender on shared scene"))return false;
    const auto pos=wall->pos();wall->decrease_health(10000);
    if(!check(!wall->isVisible()&&!p->CheckFree(int(pos.x()),int(pos.y())),"destroyed unit frees grid cell"))return false;
    const int before=board.items().size();
    for(int i=0;i<50;++i)drag(*p,p->cardPosition(0),QPointF(-50,-50));
    if(!check(board.items().size()==before,"50 cancelled drags leave no preview items"))return false;
    // Both views and scores reset independently in a fresh board.
    QGraphicsScene fresh;plantScreen nextP(&fresh);zombiescreen nextZ(&fresh);
    if(!check(visibleCount<plant>(fresh)==0&&visibleCount<zombie>(fresh)==0&&nextP.score()==800&&nextZ.score()==1000,"new session starts clean"))return false;
    // Combat edge cases use a separate real graphics scene.
    QGraphicsScene combat;
    auto *mine=new Plum_Mine();mine->setScale(.07);mine->setPos(200,105);combat.addItem(mine);
    auto *victim=new Regular_zombie();victim->setScale(.07);victim->setPos(200,105);combat.addItem(victim);
    int initial=victim->get_Health();victim->moveLeft();
    if(!check(!mine->isVisible()&&victim->get_Health()==initial-200,"mine collision uses actual subclass and damage"))return false;
    auto *special=new Jalapeno();special->setScale(.07);special->setPos(400,105);combat.addItem(special);
    auto *other=new Regular_zombie();other->setScale(.07);other->setPos(400,253);combat.addItem(other);
    initial=victim->get_Health();int otherHealth=other->get_Health();special->Attack_Jalapeno();
    if(!check(victim->get_Health()==qMax(0,initial-300)&&other->get_Health()==otherHealth,"row attack affects only matching row"))return false;
    auto *shot=new bullet(25);shot->setPos(other->pos());combat.addItem(shot);shot->move();
    if(!check(other->get_Health()==otherHealth-25,"projectile damages actual target"))return false;
    // Production coordinator: real timing / breach / new round.
    auto wait=[](int milliseconds){QEventLoop loop;QTimer::singleShot(milliseconds,&loop,&QEventLoop::quit);loop.exec();};
    LocalSession timed(100);timed.show();wait(160);
    if(!check(timed.isFinished()&&timed.winner()=="Defender wins"&&!timed.defenderView()->isEnabled(),"full timeout ends and freezes round"))return false;
    timed.startRound();
    if(!check(!timed.isFinished()&&timed.defenderView()->isEnabled()&&timed.defenderView()->score()==800,"restart resets score and controls"))return false;
    LocalSession breached(5000);breached.show();
    auto *runner=new Regular_zombie();runner->setPos(105,37);breached.sharedScene()->addItem(runner);runner->moveLeft();wait(80);
    if(!check(breached.isFinished()&&breached.winner()=="Attacker wins","breach ends local round"))return false;
    // Verify the real menu button starts the shared local session.
    Game_Menu menu;menu.show();
    menu.findChild<QPushButton*>("start_pushButton")->click();
    LocalSession *started=nullptr;
    for(auto *window:QApplication::topLevelWidgets())
        if(auto *candidate=dynamic_cast<LocalSession*>(window);candidate&&candidate!=&timed&&candidate!=&breached)started=candidate;
    if(!check(started&&started->defenderView()->scene()==started->attackerView()->scene(),"menu starts local session"))return false;
    started->close();
    QCoreApplication::sendPostedEvents(nullptr,QEvent::DeferredDelete);
    // Real resource timer, not manually invoked.
    LocalSession live(20000);live.show();
    wait(5400);
    if(!check(live.defenderView()->resourceItem()->isVisible()&&live.attackerView()->resourceItem()->isVisible(),"resource timers spawn on both roles"))return false;
    wait(3400);
    if(!check(!live.defenderView()->resourceItem()->isVisible()&&!live.attackerView()->resourceItem()->isVisible(),"uncollected resources expire"))return false;
    qInfo()<<"INTERACTION TESTS PASSED:"<<passed;
    return true;
}
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    if (app.arguments().contains("--interaction-test")) return interactionTests() ? 0 : 1;
    if (app.arguments().contains("--local")) { LocalSession local; local.show(); return app.exec(); }
    if (app.arguments().contains("--smoke-test")) {
        QDirIterator images(":/img", QDir::Files, QDirIterator::Subdirectories);
        int count = 0;
        while (images.hasNext()) {
            auto path = images.next();
            if (QPixmap(path).isNull()) { qCritical() << "Invalid resource" << path; return 1; }
            ++count;
        }
        if (!count) return 2;
        First_page menu;
        plantScreen plants;
        zombiescreen zombies;
        if (plants.Round_X(100) != 125 || plants.Round_Y(20) != 37 ||
            plants.Round_X(-1) != -1 || plants.CheckFree(125, 37)) return 3;
        plants.MakeFull(510,400);
        if (!plants.CheckFree(510,400) || !plants.CheckFree(-1,-1)) return 4;
        Walnut barrier;
        barrier.decrease_health(50);
        if (barrier.get_Health() != 350) return 5;
        Regular_zombie attacker;
        attacker.decrease_health(10000);
        if (attacker.get_Health() != 0) return 6;
        person profile; profile.Set_UserName("demo");
        if (profile.Get_UserName() != "demo") return 7;
        QTemporaryDir temp;
        const auto oldDir = QDir::currentPath();
        if (!temp.isValid() || !QDir::setCurrent(temp.path())) return 8;
        {
            SignUp signup;
            auto fill = [](QWidget &w, const char *key, const QString &value) {
                auto *field = w.findChild<QLineEdit*>(key);
                if (!field) return false;
                field->setText(value);
                return true;
            };
            const QString demoPassword = "DemoTest123";
            if (!fill(signup, "Name_lineEdit", "Demo") ||
                !fill(signup, "Username_lineEdit", "demo") ||
                !fill(signup, "Phone_lineEdit", "9000000000") ||
                !fill(signup, "Email_lineEdit", "demo@example.invalid") ||
                !fill(signup, "Password_lineEdit", demoPassword)) return 9;
            signup.findChild<QPushButton*>("Next_PushButton")->click();
            QFile record("UsersInfo.txt");
            if (!record.open(QIODevice::ReadOnly)) return 10;
            const auto data = record.readAll();
            const auto digest = QCryptographicHash::hash(demoPassword.toUtf8(), QCryptographicHash::Sha256).toHex();
            if (!data.contains(digest) || data.contains(demoPassword.toUtf8())) return 11;
            LogPage login;
            login.show();
            fill(login, "Usernamel_lineEdit", "demo");
            fill(login, "Password_lineEdit", "Incorrect123");
            login.findChild<QPushButton*>("Next_pushButton")->click();
            if (!login.isVisible()) return 12;
            fill(login, "Password_lineEdit", demoPassword);
            login.findChild<QPushButton*>("Next_pushButton")->click();
            if (login.isVisible()) return 13;
        }
        QDir::setCurrent(oldDir);
        qInfo() << "PASS: resources" << count << "; grid bounds/occupancy; entity damage; profile record; signup and login";
        menu.show();
        QTimer::singleShot(1200, &app, &QApplication::quit);
        return app.exec();
    }
    First_page menu;
    menu.show();
    return app.exec();
}

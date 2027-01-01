#include <QApplication>
#include <QTimer>
#include <QDirIterator>
#include <QDebug>
#include <QTemporaryDir>
#include <QDir>
#include <QFile>
#include <QPushButton>
#include <QCryptographicHash>
#include "signup.h"
#include "logpage.h"
#include "first_page.h"
#include "plantscreen.h"
#include "zombiescreen.h"
#include "person.h"
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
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

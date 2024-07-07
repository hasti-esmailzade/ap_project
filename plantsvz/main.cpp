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
    return a.exec();
}


#include <plantscreen.h>
#include <QApplication>
#include <zombiescreen.h>
#include <first_page.h>
#include "signup.h"
#include <QFile>
#include <QVector>
#include "gamemenu.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
     //MainWindow w;
     //w.show();

    First_page f;
    f.show();

    //SignUp s;
    //s.show();

    //QFile userfile("UsersInfo.txt");
   // if(!userfile.open(QIODevice :: WriteOnly | QIODevice :: Append | QIODevice :: Text)){
    //    qDebug() << "File cannot be opened.";
    //}
    //QTextStream out(&userfile);

    //out << "Maryam" << "\n"  << "marwithoner" << "\n" << "09136538254" << "\n" << "m@gmail.com" <<"\n" << "54e524r61r" << "\n";
    //userfile.flush();

    //LogPage l;
    //l.show();

    //ForgotPassword fp;
    //fp.show();


    return a.exec();
}

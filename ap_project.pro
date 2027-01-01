QT += core gui widgets
CONFIG += c++17
TARGET = GridCoursework
INCLUDEPATH += $$PWD
SOURCES += sun.cpp first_page.cpp forgotpassword.cpp plantscreen.cpp zombiescreen.cpp plantcard.cpp zombie.cpp signup.cpp brain.cpp boomerangbullet.cpp zombiecard.cpp game_menu.cpp plant.cpp bullet.cpp main.cpp editinfo.cpp logpage.cpp
HEADERS += local_session.h person.h plant.h first_page.h zombiecard.h plantcard.h logpage.h plantscreen.h editinfo.h forgotpassword.h bullet.h game_menu.h boomerangbullet.h zombiescreen.h brain.h sun.h zombie.h signup.h
FORMS += signup.ui editinfo.ui logpage.ui first_page.ui forgotpassword.ui game_menu.ui
RESOURCES += pictures.qrc

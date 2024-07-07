QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    brain.cpp \
    card.cpp \
    main.cpp \
    mainwindow.cpp \
    plant.cpp \
    plantscreen.cpp \
    plantshop.cpp \
    sun.cpp \
    zombie.cpp \
    zombiescreen.cpp \
    zombieshop.cpp

HEADERS += \
    brain.h \
    card.h \
    mainwindow.h \
    plant.h \
    plantscreen.h \
    plantshop.h \
    sun.h \
    zombie.h \
    zombiescreen.h \
    zombieshop.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    pictures.qrc

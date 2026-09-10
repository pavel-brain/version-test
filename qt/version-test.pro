QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets network

CONFIG += c++11 c++14 c++17 c++2a c++2b
VERSION = 1.0.6.3
DEFINES += \
    APP_NAME=\\\"$$TARGET\\\" \
    APP_VERSION=\\\"$$VERSION\\\"

win32:LIBS += -lVersion

INCLUDEPATH += ..

SOURCES += \
    main.cpp

HEADERS += \
    ../ver-test.h

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

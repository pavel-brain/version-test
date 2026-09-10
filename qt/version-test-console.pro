QT = core

CONFIG += c++11 c++14 c++17 c++2a c++2b cmdline
VERSION = 1.0.6
DEFINES += \
    APP_NAME=\\\"$$TARGET\\\" \
    APP_VERSION=\\\"$$VERSION\\\" \
    APP_CONSOLE

win32:LIBS += -lVersion

INCLUDEPATH += ..

SOURCES += \
        main.cpp

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

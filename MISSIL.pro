QT       += core gui widgets printsupport

TARGET = MISSIL
TEMPLATE = app

CONFIG += c++17
DEFINES += _USE_MATH_DEFINES

msvc: QMAKE_CXXFLAGS += /utf-8
macx: QMAKE_APPLE_DEVICE_ARCHS = x86_64 arm64

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    qcustomplot.cpp

HEADERS += \
    mainwindow.h \
    qcustomplot.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

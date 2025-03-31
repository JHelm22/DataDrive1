QT += core gui widgets

CONFIG += c++17
TEMPLATE = app
TARGET = helmUI

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    secondwindow.cpp

HEADERS += \
    mainwindow.h \
    secondwindow.h

FORMS += \
    mainwindow.ui \
    secondwindow.ui

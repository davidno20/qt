QT       += core gui
QT       += sql
QT       += widgets
QT       += axcontainer
QT       += charts
QT       += datavisualization


greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG   += c++17
/*CONFIG += qaxcontainer */


DESTDIR=$$PWD/../bin

include($$PWD/cell/cell.pri)
include($$PWD/lib/lib.pri)

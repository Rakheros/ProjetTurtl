TEMPLATE = lib
CONFIG += staticlib
#Input
HEADERS += ./argumentIndex.hh ./condition.hh ./constante.hh ./expression.hh ./expressionBinaire.hh ./expressionUnaire.hh
SOURCES += ./argumentIndex.cc ./condition.cc ./constante.cc ./expressionBinaire.cc ./expressionUnaire.cc
DEFINES += MAKE_TEST_LIB
QT += widgets

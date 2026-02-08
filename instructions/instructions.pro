TEMPLATE = lib
CONFIG += staticlib
#Input
HEADERS += ./instruction.hh ./instructionRepetable.hh ./instructionDeplacer.hh ./instructionTourner.hh ./instructionSi.hh ./instructionTantQue.hh ./instructionRepeter.hh ./programme.hh ./instructionFonction.hh ./instructionCouleur.hh ./fonctionManager.hh
SOURCES += ./instruction.cc ./instructionRepetable.cc ./instructionDeplacer.cc ./instructionTourner.cc ./instructionSi.cc ./instructionTantQue.cc ./instructionRepeter.cc ./programme.cc ./instructionFonction.cc ./instructionCouleur.cc ./fonctionManager.cc
DEFINES += MAKE_TEST_LIB
QT += widgets

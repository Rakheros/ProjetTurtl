#include "instructionTourner.hh"

InstructionTourner::InstructionTourner(DirectionLaterale direction) : _direction(direction) {}

void InstructionTourner::executer(JardinRendering *jardin, const ArgumentListPtr &arguments) const {
    int idTortue = nbRepetitions() ? nbRepetitions()->calculer(jardin, arguments) : -1;
    if (idTortue != -1) return tourner(jardin, idTortue);
    for (int i = 0; i < jardin->nombreTortues(); i++) tourner(jardin, i);
}

void InstructionTourner::tourner(JardinRendering *jardin, int idTortue) const {
    int angle = jardin->orientation(idTortue);
    switch (_direction) {
    case DirectionLaterale::droite:
        angle += 90;
        break;
    case DirectionLaterale::gauche:
        angle -= 90;
        break;
    }
    jardin->changeOrientation(idTortue, angle%360);
}
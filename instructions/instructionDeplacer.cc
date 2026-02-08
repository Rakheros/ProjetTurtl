#include "instructionDeplacer.hh"

InstructionDeplacer::InstructionDeplacer(int baseStep)
    : InstructionRepetable(), _baseStep(baseStep) {}

void InstructionDeplacer::executer(JardinRendering *jardin, const ArgumentListPtr &arguments) const {
    if (idTortue() > -1) deplacerTortue(jardin, arguments, idTortue());
    else for (std::size_t i = 0; i < jardin->getTortues().size(); i++) deplacerTortue(jardin, arguments, i);
}

void InstructionDeplacer::deplacerTortue(JardinRendering *jardin, const ArgumentListPtr &arguments, int idTortue) const {
    if (nbRepetitions() == nullptr) {
        deplacerTortueSimple(jardin, idTortue, false);
        return;
    }
    int i = 0, nbRep = nbRepetitions()->calculer(jardin, arguments);
    bool reculer = false;
    if (nbRep < 0) {
        nbRep *= -1;
        reculer = true;
    }
    while (i < nbRep && deplacerTortueSimple(jardin, idTortue, reculer)) i++;
}

bool InstructionDeplacer::deplacerTortueSimple(JardinRendering *jardin, int idTortue, bool reculer) const {
    int orientation = jardin->orientation(idTortue)/90;
    int newX, newY;
    int step = _baseStep;
    if (reculer) step *= -1;
    switch (orientation) {
    case 0: // 0 C'EST VERS LE HAUT (on retient avec la rime)
        newX = jardin->position(idTortue).x();
        newY = jardin->position(idTortue).y() - step;
        break;
    case 1:
        newX = jardin->position(idTortue).x() + step;
        newY = jardin->position(idTortue).y();
        break;
    case 2:
        newX = jardin->position(idTortue).x();
        newY = jardin->position(idTortue).y() + step;
        break;
    case 3:
        newX = jardin->position(idTortue).x() - step;
        newY = jardin->position(idTortue).y();
        break;
    default:
        newX = 0;
        newY = 0;
        break;
    }
    if (newX < 0 || newX > jardin->tailleJardin().width() || newY < 0 || newY > jardin->tailleJardin().height()) return false; // sortie jardin
    jardin->changePosition(idTortue, newX, newY);
    return true;
}
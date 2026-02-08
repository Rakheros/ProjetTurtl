#include "instructionCouleur.hh"

InstructionCouleur::InstructionCouleur(int couleur)
    : Instruction(), _couleur(couleur) {}

void InstructionCouleur::executer(JardinRendering *jardin, const ArgumentListPtr &arguments) const {
    if (idTortue() != -1) return changerCouleur(jardin, idTortue());
    for (int i = 0; i < jardin->nombreTortues(); i++) changerCouleur(jardin, i);
}

void InstructionCouleur::changerCouleur(JardinRendering *jardin, int idTortue) const {
    jardin->changeCouleur(idTortue, (_couleur >> 8)&0xff, (_couleur >> 4)&0xff, _couleur&0xff);
}
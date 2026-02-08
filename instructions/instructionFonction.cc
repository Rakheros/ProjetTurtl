#include "instructionFonction.hh"

#include <stdexcept>

InstructionFonction::InstructionFonction(const ArgumentListPtr &arguments, const std::string &nom, FonctionManager &fonctionManager)
    : _arguments(arguments), _nom(nom), _fonctionManager(&fonctionManager) {
    _fonctionManager->ajouterFonction(nom);
}

void InstructionFonction::executer(JardinRendering *jardin, const ArgumentListPtr &arguments) const {
    ProgrammePtr prog = _fonctionManager->get(_nom);
    if (prog == nullptr) throw std::invalid_argument("Fonction non existante : " + _nom);
    prog->executer(jardin, _arguments);
}
#include "fonctionManager.hh"

const ProgrammePtr &FonctionManager::get(const std::string &nom) const {
    return _fonctions.at(nom);
}

void FonctionManager::set(const std::string &nom, ProgrammePtr fonction) {
    _fonctions[nom] = fonction;
}

void FonctionManager::ajouterFonction(const std::string &nom) {
    if (_fonctions.find(nom) == _fonctions.end()) _fonctions[nom] = nullptr;
}
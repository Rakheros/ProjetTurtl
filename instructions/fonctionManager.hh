#pragma once

#include <map>
#include <string>

#include "programme.hh"

class FonctionManager {
private:
    std::map<std::string, ProgrammePtr> _fonctions;

public:
    FonctionManager() = default;
    const ProgrammePtr &get(const std::string &nom) const;
    void set(const std::string &nom, ProgrammePtr fonction);
    void ajouterFonction(const std::string &nom);
};

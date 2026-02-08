#pragma once

#include <variant>
#include <list>

#include "instruction.hh"
#include "fonctionManager.hh"

class InstructionFonction : public Instruction {
private:
    ArgumentListPtr _arguments;
    std::string _nom;
    FonctionManager *_fonctionManager;

public:
    InstructionFonction(const ArgumentListPtr &arguments, const std::string &nom, FonctionManager &fonctionManager);
    void executer(JardinRendering *jardin, const ArgumentListPtr &arguments = nullptr) const override;
};
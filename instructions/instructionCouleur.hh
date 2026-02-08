#pragma once

#include "instruction.hh"

class InstructionCouleur : public Instruction {
private:
    int _couleur;

public:
    InstructionCouleur(int couleur);
    void executer(JardinRendering *jardin, const ArgumentListPtr &arguments = nullptr) const override;
    void changerCouleur(JardinRendering *jardin, int idTortue) const;
};
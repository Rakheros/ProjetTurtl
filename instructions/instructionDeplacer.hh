#pragma once

#include "instructionRepetable.hh"

class InstructionDeplacer : public InstructionRepetable {
private:
    int _baseStep;
public:
    InstructionDeplacer(int baseStep);
    void executer(JardinRendering *jardin, const ArgumentListPtr &arguments = {}) const override;

private:
    void deplacerTortue(JardinRendering *jardin, const ArgumentListPtr &arguments, int idTortue) const;
    bool deplacerTortueSimple(JardinRendering *jardin, int idTortue, bool reculer) const;
};
#pragma once

#include "instructionRepetable.hh"

enum class DirectionLaterale {
    droite,
    gauche
};

class InstructionTourner : public InstructionRepetable {
private:
    DirectionLaterale _direction;

public:
    InstructionTourner(DirectionLaterale direction);
    void executer(JardinRendering *jardin, const ArgumentListPtr &arguments = nullptr) const override;

private:
    void tourner(JardinRendering *jardin, int idTortue) const;
};
#pragma once

#include "../expressions/condition.hh"
#include "instruction.hh"
#include "programme.hh"

class InstructionTantQue : public Instruction {
private:
    ConditionPtr _condition;
    ProgrammePtr _programme;

public:
    InstructionTantQue(ConditionPtr condition, ProgrammePtr programme);
    void executer(JardinRendering *jardin, const ArgumentListPtr &arguments = nullptr) const override;
};
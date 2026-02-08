#pragma once

#include "../expressions/condition.hh"
#include "instruction.hh"
#include "programme.hh"

class InstructionSi : public Instruction {
private:
    ConditionPtr _condition;
    ProgrammePtr _programmeSi, _programmeSinon;

public:
    InstructionSi(ConditionPtr condition, ProgrammePtr programmeSi, ProgrammePtr programmeSinon = nullptr);
    void executer(JardinRendering *jardin, const ArgumentListPtr &arguments = nullptr) const override;
};
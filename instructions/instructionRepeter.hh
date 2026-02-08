#pragma once

#include "instruction.hh"

#include "../expressions/expression.hh"
#include "programme.hh"

class InstructionRepeter : public Instruction {
private:
    ExpressionPtr _expression;
    ProgrammePtr _programme;

public:
    InstructionRepeter(ExpressionPtr expression, ProgrammePtr programme);
    void executer(JardinRendering *jardin, const ArgumentListPtr &arguments = nullptr) const override;
};
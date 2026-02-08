#pragma once

#include "instruction.hh"
#include "../expressions/expression.hh"

class InstructionRepetable : public Instruction {
private:
    ExpressionPtr _nbRepetitions;

public:
    InstructionRepetable();
    ExpressionPtr nbRepetitions() const;
    void setNbRepetitions(ExpressionPtr nbRepetitions);
};

using InstructionRepetablePtr = std::shared_ptr<InstructionRepetable>;
#include "instructionRepetable.hh"

InstructionRepetable::InstructionRepetable()
    : Instruction(), _nbRepetitions(nullptr) {}

ExpressionPtr InstructionRepetable::nbRepetitions() const {
    return _nbRepetitions;
}

void InstructionRepetable::setNbRepetitions(ExpressionPtr nbRepetitions) {
    _nbRepetitions = nbRepetitions;
}
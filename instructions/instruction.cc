#include "instruction.hh"

Instruction::Instruction() : _idTortue(-1) {}

int Instruction::idTortue() const {
    return _idTortue;
}

void Instruction::setIdTortue(int idTortue) {
    _idTortue = idTortue;
}
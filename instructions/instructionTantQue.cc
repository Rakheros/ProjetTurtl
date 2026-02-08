#include "instructionTantQue.hh"

InstructionTantQue::InstructionTantQue(ConditionPtr condition, ProgrammePtr programme)
    : Instruction(), _condition(condition), _programme(programme) {}

void InstructionTantQue::executer(JardinRendering *jardin, const ArgumentListPtr &arguments) const {
    while (_condition->eval(jardin, arguments)) return _programme->executer(jardin, arguments);
}
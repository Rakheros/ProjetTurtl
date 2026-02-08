#include "instructionSi.hh"

InstructionSi::InstructionSi(ConditionPtr condition, ProgrammePtr programmeSi, ProgrammePtr programmeSinon)
    : Instruction(), _condition(condition), _programmeSi(programmeSi), _programmeSinon(programmeSinon) {}

void InstructionSi::executer(JardinRendering *jardin, const ArgumentListPtr &arguments) const {
    if (_condition->eval(jardin, arguments)) return _programmeSi->executer(jardin, arguments);
    if (_programmeSinon) _programmeSinon->executer(jardin, arguments);
}
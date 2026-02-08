#include "instructionRepeter.hh"

InstructionRepeter::InstructionRepeter(ExpressionPtr expression, ProgrammePtr programme) 
    : Instruction(), _expression(expression), _programme(programme) {}

void InstructionRepeter::executer(JardinRendering *jardin, const ArgumentListPtr &arguments) const {
    int n = _expression->calculer(jardin, arguments);
    for (int i = 0; i < n; i++) _programme->executer(jardin, arguments);
}
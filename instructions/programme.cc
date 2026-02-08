#include "programme.hh"

Programme::Programme()
    : _instructions() {}

void Programme::ajouterInstruction(InstructionPtr instruction) {
    _instructions.push_front(instruction);
}

void Programme::executer(JardinRendering *jardin, const ArgumentListPtr &arguments) const {
    for (const InstructionPtr &instruction : _instructions) if (instruction) instruction->executer(jardin, arguments);
}
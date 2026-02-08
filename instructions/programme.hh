#pragma once

#include <memory>
#include <list>

#include "instruction.hh"

class Programme {
private:
    std::list<InstructionPtr> _instructions;

public:
    Programme();

    void ajouterInstruction(InstructionPtr instruction);
    void executer(JardinRendering *jardin, const ArgumentListPtr &arguments = nullptr) const;
};

using ProgrammePtr = std::shared_ptr<Programme>;
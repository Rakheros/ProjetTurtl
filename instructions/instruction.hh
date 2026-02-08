#pragma once

#include <memory>

#include "../expressions/expression.hh"

class Instruction {
private:
    int _idTortue;
public:
    Instruction();
    int idTortue() const;
    void setIdTortue(int idTortue);
    virtual void executer(JardinRendering *jardin, const ArgumentListPtr &arguments = nullptr) const = 0;
};

using InstructionPtr = std::shared_ptr<Instruction>;
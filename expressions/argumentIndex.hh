#pragma once

#include "expression.hh"

class ArgumentIndex : public Expression {
private:
    unsigned int _argumentIndex;

public:
    ArgumentIndex(int argumentIndex);
    double calculer(JardinRendering *jardin, const ArgumentListPtr &arguments) const override;
};
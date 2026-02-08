#pragma once
#include <vector>
#include <memory>
#include <variant>

#include "../GUI/jardinRendering.hh"

class Expression;
using ExpressionPtr = std::shared_ptr<Expression>;
using ArgumentList = std::vector<ExpressionPtr>;
using ArgumentListPtr = std::shared_ptr<ArgumentList>;

class Expression {
public:
    virtual double calculer(JardinRendering *jardin, const ArgumentListPtr &arguments = {}) const = 0;
};



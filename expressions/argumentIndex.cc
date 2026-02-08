#include "argumentIndex.hh"

#include <stdexcept>

#include "condition.hh"

ArgumentIndex::ArgumentIndex(int argumentIndex) : _argumentIndex(argumentIndex) {}

double ArgumentIndex::calculer(JardinRendering *jardin, const ArgumentListPtr &arguments) const {
    if (arguments == nullptr) throw std::invalid_argument("Pas d'arguments passés à la fonction !");
    if (arguments->size() <= _argumentIndex) throw std::invalid_argument("Pas assez d'arguments passés à la fonction !");
    return arguments->at(_argumentIndex)->calculer(jardin, arguments);
}
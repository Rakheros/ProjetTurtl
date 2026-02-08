#include "constante.hh"

Constante::Constante(double valeur) : _valeur(valeur) {}

double Constante::calculer(JardinRendering *jardin, const ArgumentListPtr &arguments) const {
    return _valeur;
}

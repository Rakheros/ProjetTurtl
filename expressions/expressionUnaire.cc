#include "expressionUnaire.hh"

ExpressionUnaire::ExpressionUnaire(ExpressionPtr exp, OperateurUnaire op):
    _exp(exp), _op(op) {

}

double ExpressionUnaire::calculer(JardinRendering *jardin, const ArgumentListPtr &arguments) const {
    double exp = _exp->calculer(jardin, arguments);
    switch (_op) {
        case OperateurUnaire::neg: return -exp;
        default: return 0;
    }
}
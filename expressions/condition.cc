#include "condition.hh"

Condition::Condition(const Objets &objet, const Directions &direction) 
    : _pasde(false), _objet(objet), _direction(direction), _idTortue(-1) {}

void Condition::pasde() {
    _pasde = true;
}

void Condition::setIdTortue(int idTortue) {
    _idTortue = idTortue;
}

bool Condition::eval(JardinRendering *jardin, const ArgumentListPtr &arguments) const {
    if (_idTortue != -1) return evalSimple(_idTortue, jardin, arguments);
    for (int i = 0; i < jardin->nombreTortues(); i++) if (!evalSimple(i, jardin, arguments)) return false;
    return true;
}

bool Condition::evalSimple(int idTortue, JardinRendering *jardin, const ArgumentListPtr &arguments) const {
    int x = jardin->position(idTortue).x();
    int y = jardin->position(idTortue).y();
    int dir = jardin->orientation(idTortue)/90;
    switch (_direction) {
        case Directions::devant: break;
        case Directions::adroite: dir++; break;
        case Directions::derriere: dir+=2; break;
        case Directions::agauche: dir+=3; break;
        default: break;
    }
    dir %= 4;
    if (dir%2) {        // 0 ou 2
        y += 1 - dir;   // 0 -> 1 (haut), 2 -> -1 (bas)
    } else {            // 1 ou 3
        x += 2 - dir;   // 1 -> 1 (droite), 3 -> -1 (gauche)
    }
    switch (_objet) {
    case Objets::mur:
        return jardin->estMur(x, y) != _pasde;
        break;
    case Objets::vide:
        return jardin->estVide(x, y) != _pasde;
        break;
    default:
        break;
    }
    return true; // comme ça pas de warnings
}
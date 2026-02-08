#pragma once

#include <memory>

#include "expression.hh"

enum class Objets {
    mur,
    vide
};

enum class Directions {
    devant,
    derriere,
    adroite,
    agauche
};

class Condition {
private:
    bool _pasde;
    Objets _objet;
    Directions _direction;
    int _idTortue;

public:
    Condition(const Condition &) = default;
    Condition(const Objets &objet, const Directions &direction);

    void pasde();
    void setIdTortue(int idTortue);
    bool eval(JardinRendering *jardin, const ArgumentListPtr &arguments = {}) const;

private:
    bool evalSimple(int idTortue, JardinRendering *jardin, const ArgumentListPtr &arguments = {}) const;
};

using ConditionPtr = std::shared_ptr<Condition>;
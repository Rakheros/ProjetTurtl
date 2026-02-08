#pragma once

#include <map>
#include <vector>
#include <iostream>
#include <QtCore/QPoint>
#include <QtGui/QColor>
#include <QtCore/QSize>

#include "../GUI/jardinRendering.hh"
#include "../instructions/programme.hh"
#include "../instructions/fonctionManager.hh"

class JardinHandler;

class Driver {
private:      
    JardinHandler * monJardin;
    FonctionManager _fonctionManager;
    std::vector<InstructionPtr> _programme;
    
public:
    Driver(JardinHandler * J);
    ~Driver();
    const ProgrammePtr &getFonction(const std::string &nom) const;
    FonctionManager &getFonctionManager();
    void setFonction(const std::string &nom, ProgrammePtr fonction);
    void ajouterFonction(const std::string &nom);
    void executer();
    void ajouterInstruction(InstructionPtr instruction);
    JardinRendering *getJardin();
    void dessiner();
/* EXEMPLE */
    void nouveauJardin(std::string nomJardin);
    void nettoyerJardin();
    void quit();
    void setNbTortues(int n);
};

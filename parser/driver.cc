#include "driver.hh"
#include "jardinHandler.hh"

Driver::Driver(JardinHandler * J)
    : monJardin(J), _fonctionManager(), _programme() {}

Driver::~Driver() {
	delete monJardin;
}

JardinRendering *Driver::getJardin() {
    return monJardin->getJardin();
}

const ProgrammePtr &Driver::getFonction(const std::string &nom) const {
    return _fonctionManager.get(nom);
}

FonctionManager &Driver::getFonctionManager() {
    return _fonctionManager;
}

void Driver::setFonction(const std::string &nom, ProgrammePtr fonction) {
    _fonctionManager.set(nom, fonction);
}

void Driver::ajouterFonction(const std::string &nom) {
    _fonctionManager.ajouterFonction(nom);
}

void Driver::executer() {
    for (InstructionPtr instruction : _programme) instruction->executer(monJardin->getJardin());
    _programme.clear();
}

void Driver::ajouterInstruction(InstructionPtr instruction) {
    _programme.push_back(instruction);
}
void Driver::dessiner(){
    monJardin->dessiner();
}

// EXEMPLES

void Driver::nouveauJardin(std::string nomJardin){
    getJardin()->construction(nomJardin);
}

void Driver::nettoyerJardin() {
    getJardin()->nettoyerJardin();
}

void Driver::quit() {
    QCoreApplication::quit();
}

void Driver::setNbTortues(int n) {
    while (getJardin()->nombreTortues() < n) getJardin()->nouvelleTortue();
    while (getJardin()->nombreTortues() > n) getJardin()->supprimerTortue(getJardin()->nombreTortues() - 1);
}
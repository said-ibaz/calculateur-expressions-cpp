#include "pile.h"
#include <string>

Pile::Pile() : tete(nullptr) {}

Pile::~Pile() {
    while (!estVide()) {
        depiler();
    }
}

void Pile::empiler(double val) {
    maillon* nouveau = new maillon(val);
    nouveau->suiv = tete;
    tete = nouveau;
}

double Pile::depiler() {
    if (estVide()) {
        return 0;
    }
    maillon* temp = tete;
    double valeur = temp->info;
    tete = tete->suiv;
    delete temp;
    return valeur;
}

bool Pile::estVide() const {
    return tete == nullptr;
}

void Pile::afficher() const {
    maillon* temp = tete;
    std::cout << "pile: ";
    while (temp) {
        std::cout << temp->info << " ";
        temp = temp->suiv;
    }
    std::cout << std::endl;
}

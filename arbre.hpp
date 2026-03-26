#ifndef ARBRE_HPP
#define ARBRE_HPP

#include "noeud.hpp"
#include <string>

class arbre {
private:
    noeud* racine; // on cree le prmier element de larbre un pointeure vers la racine

public: //les fonction qui sont la appelle les fonction privve dans la main
    arbre(); //un conturtcuer sans argument
    arbre(const std::string& expressionInfixe); //un contructeur darbre  qui appel la fontion prvve contruireArbre
    ~arbre();//un destructeure qui appele la fontdion prive detruire
    double evaluer() const; //une fonction evaluer qui appel la fontion prive evluer
    void afficherInfixe() const;//une fnction qui affiche une expression avec des parenthes qui appel la fontion prive evaluer
    arbre* deriver(char variable);//une fontion qui appel la fonciton prive derviver

private: //les fonction qui sont la sont ulise dans larbre.cpp et cest eux qui contient tous le code de la fonction et peut accede aa la racine 
    noeud* construireArbre(std::string* T, int N);//une fontion qui contruit larbre
    double evaluer(noeud* n) const;//une fontion qui evalue et calcule larbre
    void afficherInfixe(noeud* n) const;//fontion qui affiche en parenthes l'expression
    void detruire(noeud* n);//fontio qui dettuir larbre
    noeud* deriver(noeud* n, char variable); // fonction récursive de dérivation qui retourn un noeud du nouvelle arbre
    noeud* copier(noeud* n); // pour copier un arbre unn foncion prive
};

#endif

#ifndef PILE_H
#define PILE_H

#include <iostream>

struct maillon {
    double info;
    maillon* suiv;

    maillon(double val) : info(val), suiv(nullptr) {}
};

class Pile 
{
private:
    maillon* tete;

public:
    Pile(); 
    ~Pile();
    void empiler(double val);
    double depiler();
    bool estVide() const;
    void afficher() const;
    
};

#endif

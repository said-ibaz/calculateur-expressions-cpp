#include <iostream>
#include "pile.h"
#include "evaluer.hpp"
#include <string>
using namespace std;

double evaluer(string* T, int N) { //fonction qui calcule
    Pile p; //on cree un objet

    for (int i = 0; i < N; i++) { // on parcours lexpression
        if (T[i] == "+") { //si on trouve + on met le resualt de y + x dans la pile 
            double x = p.depiler();
            double y = p.depiler();
            p.empiler(y + x);
        } else if (T[i] == "-") {//si on trouve - on met le resualt de y - x dans la pile 
            double x = p.depiler();
            double y = p.depiler();
            p.empiler(y - x);
        } else if (T[i] == "*") { //si on trouve * on met le resualt de y * x dans la pile 
            double x = p.depiler();
            double y = p.depiler();
            p.empiler(y * x);
        } else if (T[i] == "/") { //si on trouve / on met le resualt de y / x avec x!=0 dans la pile 
            double x = p.depiler();
            double y = p.depiler();
            if (x == 0) {
                cout << "Erreur : division par zéro" << endl;
                return 0;
            }
            p.empiler(y / x);  
        }
        else {
            // Protection anti-variable : X, Y si cest une variable alors on vas pas evaluer 
            if (T[i] == "X") {
                cout << "Erreur : l'expression contient une variable non numérique : " << T[i] << endl;
                return 0;
            }
        
            // Sinon, c'est bien un nombre  on peut convertir dune chinae de carachtere vers un float grace a stod
            double val = stod(T[i]);
            p.empiler(val);
        }
    }

        //pour recuperer le resultat final 
        if (!p.estVide()) { 
            return p.depiler();
        } else {
            cout << "Erreur : pile vide à la fin de l'évaluation" << endl;
            return 0;
        }
}
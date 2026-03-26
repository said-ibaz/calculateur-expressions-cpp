#include <iostream>
#include "pile.h"             
#include "conversion.hpp"     
#include "arbre.hpp"  
#include "evaluer.hpp"       

using namespace std;

int main() {
    // Expression en notation infixée 
    string expr ;
    cout<<"entrer une expersionn infix : ";
    cin>>expr;


    //Conversion infixe vers  suffixée
    string suffixe = infixeVersSuffixe(expr);
    cout << "Expression infixee : " << expr << endl;
    cout << "Expression suffixee : " << suffixe << endl;

    //Vérifier si l'expression contient des variables
    bool contientVariable = false;
    for (char c : expr) {
        if (c == 'X' ) {
            contientVariable = true;
            break;
        }
    }

    //  Évaluation avec la pile (seulement si pas de variable)
    if (!contientVariable) {
        string T[100];
        int N;
        decouperExpression(suffixe, T, N);
        double resultatPile = evaluer(T, N);
        cout << "Resultat avec la pile : " << resultatPile << endl;
    } else {
        cout << "Evaluation avec la pile ignoree (expression contient des variables)." << endl;
    }

    //  Construction de l'arbre
    arbre a(expr);
    cout << "Affichage infixe via arbre  : ";
    a.afficherInfixe();
    cout << endl;

    //  Évaluation avec l'arbre (si pas de variable)
    if (!contientVariable) {
        double resultatArbre = a.evaluer();
        cout << "Resultat via arbre : " << resultatArbre << endl;
    } else {
        cout << "Evaluation via arbre ignoree (expression contient des variables)." << endl;
    }

    //  DÉRIVATION 
    cout << "Derivation";
    arbre* d = a.deriver('X'); // Dériver par rapport à 'X'
    cout << "Derivee de l'expression par rapport a X : ";
    d->afficherInfixe();
    cout << endl;

    return 0;
}

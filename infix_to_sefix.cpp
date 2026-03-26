#include <iostream>
#include <string>
#include "pile.h"
using namespace std;
//la pile est temporaire on ajoute tous les operation et les parenthes
//la sortie est final et ajout leschffreet lettre quon trouve
bool estOperateur(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^'; //verfiei si cest un operteur
}

int priorite(char op) { //definir les prioriite des operation
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    if (op == '^') return 3;
    return 0;
}

string infixeVersSuffixe( const string&expr) {
    string pile[100]; //cree un tableaux comme une pile 
    int sommet = -1; //le prmier elelemt de la pile son sommet
    string sortie = ""; // on cree une chaine de caractrer pour stocke le resultat finale

    for (int i = 0; i < expr.length(); i++) { 
        char c = expr[i];  // on parcour toute la chaine de caractere on creant un c de type char 

        if (c == ' ') continue; //on ignore les espace

        if (isdigit(c) || isalpha(c)) // si ces une lettre ou nombre on lajoute direc a la sortie
        {
            sortie += c; 
            sortie += ' ';
        }
        else if (c == '(') 
        {
            pile[++sommet] = c; //si on recontre ( on lajoute a la pile
        } else if (c == ')')
        {   while (sommet >= 0 && pile[sommet][0] != '(') // sommet >=0 veut dire que la pile nest pas vide
                                                          //pile[sommet][0]  veut dire le prmier caractere de la chiane string
            { 
                sortie += pile[sommet--]; //depiler tous les operateur avant la (
                sortie += ' '; //on laisse un  espace
            }
            if (sommet >= 0) sommet--; //  quand onrecontre (on l'enleve
        }
        else if (estOperateur(c)) { //si c est un opreateure
            while (sommet >= 0 && priorite(c) <= priorite(pile[sommet][0])) //on veruifie que la pile nest pas vide
                                        //on verifie que la priorite de c est petie ou egale a celle du pren=mier element car on doit toujour commenc avec loperatuer qui a le plus de prioite 
            {
                sortie += pile[sommet--]; //depiler l'opertuer et on lajoute a la sortie car il est plus grand que le c et l'ajouter a la sortie
                sortie += ' ';
            }
            pile[++sommet] = c; //et quand on a fini d'emplier tous les operatue avec plus d eprioeirte que c on empile c  et l'ajouer a la pile
        }
    }

    while (sommet >= 0) { //tnsque la pile nest pas vide 
        sortie += pile[sommet--]; //on depile tous le reste a la sortie eton laisse des espace
        sortie += ' ';
    }

    return sortie; 
}

void decouperExpression(const std::string& expr, std::string* T, int& N) {
    string temp = ""; //cree une chiane temporaire vide 
    N = 0;//on cree le debut de la chaine
    for (int i = 0; i < expr.length(); i++) { //on parcour chaue elelemt de la chaine
        if (expr[i] == ' ') { //si l'elemnt de la chain est un espace 
            if (temp != "") { //si temp contient un truc on le stock dans le tableaux
                T[N++] = temp; //on ajoute l'elemt a la chaine temp et increment a capacite de n 
                temp = ""; // on remet temp vide pour stocke dautre valeur
            }
        }
        else
        {
            temp += expr[i]; //si cest un caracthere on la stock dans temp car il peutque un caarcther cintenir deux elemt comme 42 donc on le tock dans temp dabord 
        }
    }
    if (temp != "") T[N++] = temp;// on rajoute le dernie charchter mauelement car ya pas depace apres lui pour que la boulce va le faire
}

// extern double evaluer(string* T, int N); // fonction définie dans main.cpp



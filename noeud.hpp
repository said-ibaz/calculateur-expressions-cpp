#ifndef NOEUD_HPP
#define NOEUD_HPP
using namespace std;
#include <string>

class noeud
{
public:
char type ; // type de noeud ‘o’ pour opérateur et ‘f’ pour float.
char ope ; // il a une valuer quend le type est o donc un operatuer '+'  ou bien une varibale X 
double val ; // il a une valuer quend le type est f donc un float '12' ...
noeud * fg, * fd ; //le fils gqauche et droit 
public : 
//le fg et fd sont null si le type n'est pas d'enfant comme la varieble et le nombre 
//mais si cest un operateur il doit avoir un evaleur qui est soit u nombre soit un autre opreateru
//un consturcteur qui permt de cree un noeud du type float donc type f 
noeud(double v){
    type = 'f'; // type float 
    val = v; //la valuer du float 
    ope = '\0';     //ya pas de valuer pour loperatuer car c'est un nombre
    fg = nullptr; //null car cest la valuer na pas qulaue chose au dessus (comme dans lexepmle du tp sauf les operatuet aui on un fg et un fd aui est soit une valure soit un operatuer)
    fd = nullptr; // null car cest la valeur  na pas qulaue chose au dessus
    }
//constructeure qui permmte de cree un  neoud de type operatuer donc type o
noeud(char o, noeud* gauche, noeud* droite)  {
        type = 'o'; //type operatuer
        ope = o; //le carateher de l'operatuer '+' ...
        val = 0; //yas pas de valuer car cest un operoateure
        fg = gauche; //le fg qui est soit un nombre soit un oepratuer
        fd = droite; // le fd comme le fg
    }
//constructeure qui permmte de cree un  neoud de type variable  donc type v
noeud(char var) {
        type = 'v'; //type varibale
        ope = var;//le nom de la varibale passe en argunment
        val = 0; //donc la valeure est a 0 yas pas de valeur
        fg = nullptr; //le fg null
        fd = nullptr; //le fd est null
    }
//un distruceure pour detriuie larbre recursievement
~noeud(){
    delete fg;
    delete fd;
}

} ;
#endif

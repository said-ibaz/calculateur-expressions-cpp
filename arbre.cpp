    #include "arbre.hpp"
    #include "conversion.hpp"
    #include <iostream>
    #include <string>
    using namespace std;
    //dans la plupart des fonction on a deux fonction similaire une qui a le code et fait le travaille en prive
    //et lautre qui va lappele pour la racine de notre arbre en public 

    //on fait ca car on peut pas aacede dans le main a racine car il est privee

    //constructeure dun arbre vide
    arbre::arbre() {
        racine = nullptr;
    }


    //on contrsuit les noeud de notre arbre (prive)
    noeud* arbre::construireArbre(string* T, int N) { 
        noeud* pile[100];  //une pile  de noeud
        int sommet = -1; //on iitnialise notre pile

        for (int i = 0; i < N; i++) {
            string element = T[i]; //on prend chaque element de notre expression 
            if (element == "+" || element == "-" || element == "*" || element == "/") { //si lelement est un operateure
                noeud* droite = pile[sommet--]; //on depile la val a droit 
                noeud* gauche = pile[sommet--]; //on depile la val a gauche
                pile[++sommet] = new noeud(element[0], gauche, droite); //on cree un nouveau noued operateure et on lemet dans la pile 
            } else {
                if (element == "X" || element == "Y" || element == "Z") {
                    pile[++sommet] = new noeud(element[0]); // crée un noeud de type variable
                } else {
                    pile[++sommet] = new noeud(stod(element)); // sinon, c'est un float
                }
                //si lelement est un nombre on cree un nouvau noued et on convertirla chain de caratere en flota grace a stod et on  la met dans la pile 
            }
        }
        return pile[sommet];
    }

    ////constructeure dun arbre  (public on lutuise dans le main)
    arbre::arbre(const string& expr) { //on lui passe en argument lexpression infix
        string suffixe = infixeVersSuffixe(expr); //on la converit en suffix
        string T[100]; //on cree un tableaux pour dexouper lexpersion sufix
        int N; 
        decouperExpression(suffixe, T, N); //on decoupe lexpression 
        racine = construireArbre(T, N); //on construi notre arbre en utulsaint la fonction constuireabre en dessus 
    }

    //fonction qui parcours l'arbre et calclue larbre prend un enargument un pointeure vers un noued (prive)
    double arbre::evaluer(noeud* n) const { 
        if (!n) return 0; //si la racine est vide alors on retru rien on calclue rien
        if (n->type == 'f') return n->val;//si le noued estd type float alors on retourne un sa val
        if (n->type == 'v') {
            cout << "Erreur : tentative d'évaluer une variable '" << n->ope << "' sans val." << endl;
            return 0;
        }

        //appel recursiev sur les sous arbre
        double g = evaluer(n->fg); 
        double d = evaluer(n->fd);

        switch (n->ope) { //si le noeud est de type operateure alors elle return lersullata de l'operation
            case '+': return g + d; //addition
            case '-': return g - d; //- 
            case '*': return g * d; //mutliplication
            case '/': 
            if (d != 0)
            return g / d;
            else{return 0;} //devision et on verifie si on devise pas par 0
            default: return 0; //sinon on return 0 si ce nestpas le bon opreauter
        }
    }

    //fonction qui appale la fonciton evaluer prive de evaluer recursie  (public on lutuise dans le main)
    double arbre::evaluer() const {
        return evaluer(racine);
    }

    //fonction qui affiche un exreesion infix avec des parenthes  (prive)
    void arbre::afficherInfixe(noeud* n) const { //on lui passe un poineture vers un noued en paramtere
        if (!n) return; // si le noued est null alors on retuen 0

        if (n->type == 'o') { //si le noued est de type operatuer 
            cout << "("; //on affiche (
            afficherInfixe(n->fg); //affcihe recursivemetn le fils gauche on appelent la fonction elle meme
            cout << " " << n->ope << " "; //on laisse un espace et on affiche l'operateur et on laisse un espace
            afficherInfixe(n->fd);  //affcihe recursivemetn le fils droit on appelent la fonction elle meme
            cout << ")"; //on ferme la parnethes
        }
        else if (n->type =='f')
        {
            cout<< n->val;//affiche le float
        }
        else if (n->type ='v')
        {
            cout<<n->ope; //affiche X ou Y ou Z (variable)
        }   
    }
    //fonction qui appele la fonction afficheinfix (public on lutuise dans le main)
    void arbre::afficherInfixe() const {
        afficherInfixe(racine);
        cout << endl;
    }

    //fonction qui detriut larbre (privee)
    void arbre::detruire(noeud* n) { //on lui passe le premeir poiteure vers le neuod
        if (!n) return; //si il est null on resturn rine 
        detruire(n->fg);//on detruit la fg
        detruire(n->fd);//detrui le fd
        delete n; //on detuitla racine 
    }

    //destructeure de notre arbre  (public on lutuise dans le main)
    arbre::~arbre() {
        detruire(racine);
    }
    //foncion qui permet de copier un arbre 
    noeud* arbre::copier(noeud* n) {//on lui donne un oiteure vers un noued et retourn un nouveau  poineture vers unn noued
        if (!n) return nullptr; //si l'arbre est vide on retourn un ptr null

        if (n->type == 'f') return new noeud(n->val);//si le noeud est de type float on cree un nouveau neoud qui a la meme valuer
        if (n->type == 'v') return new noeud(n->ope);//si le noeud est de type varible on cree un nouveau neoud qui le meme ope X par exemple 
        return new noeud(n->ope, copier(n->fg), copier(n->fd)); // si le noeud est un operateur vcette ligne sexecute 
        //elle cree un nouveau noeud qui a le meme opeateure et elle appel elle meme pour coipier le fg et le fd 
    }
    //fonction qui calcule la derive 
    noeud* arbre::deriver(noeud* n, char variable) {//elle prendre en paramtre le noeud racone et la varible pour lequelle on derive 
        if (!n) return nullptr; //si la racine est null onsarret et en retourn null

        if (n->type == 'f') { //si le noeud est de type float on retrun 0 
            return new noeud(0.0);
        }

        if (n->type == 'v') {//si le noeud est une varibale 
            if (n->ope==variable)//si cets la meme varible on cree un nouvau noued avec une valuer 1 (comme la dervie de x cest 1 )
            {
                return new noeud(1.0);
            }else//si cest pas la meme alors on cree un nouvaue noueud sune valuer 0 
            {
                return new noeud(0.0);            
            }
            
            
        }
        //et si le noued est un operateure alors il conitne un fg et un fd 
        noeud* u = n->fg; //on donne un nom au fg pour meiux maniplue la derviver 
        noeud* v = n->fd; //on donne un nom au fd pour mieux maiqnpluer la derive 

        switch (n->ope) {
            case '+': //si cest un + alors on cree un noued avec la derive du gf et la derive du fd  on appleent la fonction sur le fg (u) et le fd (v) avec un + entre eux
                return new noeud('+', deriver(u, variable), deriver(v, variable));

            case '-'://si cest un - alors on cree un noued avec la derive du gf et la derive du fd  on appleent la fonction sur le fg (u) et le fd (v) avec un - entre eux
                return new noeud('-', deriver(u, variable), deriver(v, variable));

            case '*':// si c'est un * alors on cree un noued avec la derivaion de v et copier u 
                    //on cree un autre avec la derive de u et copier v 
                    //avec un operauer + entre eux comme dans les math
                return new noeud('+',
                    new noeud('*', deriver(u, variable), copier(v)),
                    new noeud('*', copier(u), deriver(v, variable))
                );
                //si c'est un / 
            case '/':
            //on cree un noeud en paramtre ( / , noeud pour le haut ,noued pour le bas )
                return new noeud('/',
                    new noeud('-', //un neoud il contient - et la derive de u et copie de v et dervive de v et copie de u(noued haute)
                        new noeud('*', deriver(u, variable), copier(v)), //u'*v
                        new noeud('*', copier(u), deriver(v, variable)) //v'*u
                    ),
                    new noeud('*', copier(v), copier(v)) //un noued avec la mutilpcation de v et u comme les math (noeud bas)
                );

            default:
                return new noeud(0.0); //si cest pas ses 4 operation on return un neud null vide
        }
    }
    //la focntion quon utulise dans le main et aui qppel la fonction prove derive 
    arbre* arbre::deriver(char variable) { //cette focnion return un arbre 
        arbre* resultat = new arbre(); // on cree un arbre vide 
        resultat->racine = deriver(racine, variable); // on appel la fonction derive et on lui donne la racien de nonteabre
        return resultat; // on return le reulat un arbre derive 
    }

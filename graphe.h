#ifndef _GRAPHE_
#define _GRAPHE_
#include"pixel.h"
#include<queue>
#include <vector>
#include <fstream>
#include"pixel.h"
#include<queue>
#include"math.h"

#include<stdlib.h>
using namespace std;
class graphe{

    public : 
    int L, C; //ligne et colonnes lu par le fichier;
    Pixel * tableau; //[L*C];
    int intensite_max ; 
    

    
    graphe(const char * nomFichier);
    ~graphe();
    
    void afficher_valeur() const;

    int get_coord(int x, int y);

    int get_voisin(int i,int j,Direction d);

    int get_voisins(int i,Direction d);

    void calcul_capacite();

    vector<int> trouver_chemin();

    private : 

}; 

#endif
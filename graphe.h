#ifndef _GRAPHE_
#define _GRAPHE_
#include"pixel.h"

class graphe{

    public : 
    int L, C; //ligne et colonnes lu par le fichier;
    Pixel * tableau; //[L*C];
    int intensite_max ;
    graphe(const char * nomFichier);
    
    



    private : 

}; 

#endif
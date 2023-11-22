#ifndef _GRAPHE
#define _GRAPHE
#include "element.h"
#include "pixel.h"
const int NIV_MAX = 100;

/*Definition d'un Noeud (Sommet)*/

class Graphe
{
    private:
    int L;
    int C;
    Pixel * tab_Voisin;
    
    public:
    Graphe(int L,int C);
    ~Graphe();
    bool est_vide();
    void vide_graphe();
    void add_adjacant(Elem & src,Elem& dest);
        
};
    


#endif


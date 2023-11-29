#include <iostream>
#include <stdlib.h>
#include "graphe.h"
using namespace std;





int main (void)
{
    graphe test("test.ascii.pgm");
    //test.afficher_valeur();
    vector<int> caca;
    test.calcul_capacite();
    caca=test.trouver_chemin();

    for (int i=0;i<4*4;i++)
    {
        cout << test.tableau[i].intensite_lumineuse << " " << endl;
    }

    return 0;
}
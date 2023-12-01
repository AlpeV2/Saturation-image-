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

    //cout<<"intensite max "<<test.intensite_max<<endl;
    /*for (int i=0;i<4*4;i++)
    {
        cout << test.tableau[i].get_intensite() << " " << endl;
        //cout << test.tableau[i].get_capacite(Source)<< " "<<endl;
    }*/
    //double kk = 0;
    //kk = test.trouver_flot_min();
    //cout<<kk <<" kk"<<endl;

    test.remplir_flot();

    return 0;
}
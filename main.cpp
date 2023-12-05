#include <iostream>
#include <stdlib.h>
#include "graphe.h"
using namespace std;





int main (void)
{
    Graphe test("test.ascii.pgm");
    //test.afficher_valeur();
    test.calcul_capacite();
    test.remplir_flot();
    return 0;
}
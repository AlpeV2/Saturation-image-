#include <iostream>
#include <stdlib.h>
#include "graphe.h"
using namespace std;





int main (void)
{
    graphe test("feep.ascii.pgm");
    //test.afficher_valeur();
    test.calcul_capacite();
    return 0;
}
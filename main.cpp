#include <iostream>
#include <stdlib.h>
#include "graphe.h"
using namespace std;





int main (void)
{
    graphe test("feep.ascii.pgm");
    test.afficher_valeur();

    return 0;
}
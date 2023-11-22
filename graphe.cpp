#include<iostream>
#include"graphe.h"
#include<string.h>
#include <fstream>
using namespace std;

graphe::graphe(const char * nomFichier) 
{
    std::ifstream ifs;
    ifs.open(nomFichier);
    if(ifs.bad())
    {std::cout<<"Impossible d'ouvrir le fichier "<<nomFichier<<" en lecture \n"; exit(1);}
    string puits;
    ifs>>puits;
    ifs>>C;
    cout<<"Les Colonnes "<<C<<endl;
    ifs>>L;
    cout<<"Les Lignes "<<L<<endl;
    ifs>>intensite_max;
    cout<<"intensité max "<<intensite_max<<endl;
    tableau=new Pixel[L*C];
    for(int i = 0;i<L*C;i++)
    {
        ifs>>tableau[i].intensite_lumineuse;
    }

    for(int i = 0;i<L;i++)
        {
        for(int j= 0;j<C;j++)
        {
            cout<<tableau[i*C+j].intensite_lumineuse<<" ";
        }
            cout<<endl;
        }

    ifs.close();




}
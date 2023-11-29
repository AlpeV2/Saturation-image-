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
    ifs>>puits;//caractère inutile
    ifs>>C;//le nombre de colonne
    ifs>>L;//le nombre de ligne
    ifs>>intensite_max;//l'intesite maximum
    
    tableau=new Pixel[L*C];
    for(int i = 0;i<L*C;i++)
    {
        ifs>>tableau[i].intensite_lumineuse;
    }
    ifs.close();
}

graphe::~graphe()
{

}

void graphe::afficher_valeur()const{

    cout<<"Les Colonnes "<<C<<endl;
    cout<<"Les Lignes "<<L<<endl;
    cout<<"intensité max "<<intensite_max<<endl;
    for(int i = 0;i<L;i++)
        {
        for(int j= 0;j<C;j++)
        {
            cout<<tableau[i*C+j].intensite_lumineuse<<" ";
        }
            cout<<endl;
        }
}



int graphe::get_coord(int i, int j)
{
    return i*C+j;
}


int graphe::get_voisin(int i,int j,Direction d)
{
     switch d 
        case Nord :
            int c=get_coord(i-1,j);
            if(0<=c<L*C)
            {
                return c;
            }
            else
            {
                return -1;
            }
        case Sud :
            int c=get_coord(i+1,j);
            if(0<=c<L*C)
            {
                return c;
            }
            else
            {
                return -1;
            }
        case Ouest :
            int c=get_coord(i,j-1);
            if(0<=c<L*C)
            {
                return c;
            }
            else
            {
                return -1;
            }
        case Est :
            int c=get_coord(i,j+1);
            if(0<=c<L*C)
            {
                return c;
            }
            else
            {
                return -1;
            }
}


#include<iostream>
#include"graphe.h"
#include<string.h>
#include <fstream>
#include"pixel.h"
#include<queue>
#include"math.h"
#include <vector>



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
    int c=0;
     switch (d){
        case Nord :
            c=get_coord(i-1,j);
            if((0<=c)&&(c<L*C))
            {
                cout<<"Nord"<<endl;
                return c;
                break;
            }
            else
            {
                return -1;
                break;
            }
            
        case Sud :
            c=get_coord(i+1,j);
            if((0<=c)&&(c<L*C))
            {
                cout<<"Sud"<<endl;
                return c;
                break;
            }
            else
            {
                return -1;
                break;
            }
        case Ouest :
            c=get_coord(i,j-1);
            if((0<=c)&&(c<L*C))
            {
                cout<<"Ouest"<<endl;
                return c;
                break;
            }
            else
            {
                return -1;
                break;
            }
        case Est :
            c=get_coord(i,j+1);
            if((0<=c)&&(c<L*C))
            {
                cout<<"Est"<<endl;
                return c;
                break;
            }
            else
            {
                return -1;
                break;
            }

        default:
            return -1;
     }
        
}
void graphe::calcul_capacite(){
    int c=0;
    int v=0;
    Direction o;
    for(int i=0;i<L;i++)
    {
        for(int j=0;j<C;j++)
        {
            c=get_coord(i,j);
            for(int k=0;k<4;k++)
            {
                o=static_cast<Direction>(k);
                v=get_voisin(i,j,o);
                if(v!=-1)
                {
                    this->tableau[c].capacite[k]=(-(tableau[c].intensite_lumineuse)-(tableau[v].intensite_lumineuse)*(tableau[v].intensite_lumineuse))/2*ecart_type;
                }    
            }
            this->tableau[c].capacite[4]=-(-alpha*log((255-tableau[c].intensite_lumineuse)/255));
            this->tableau[c].capacite[5]=-(-alpha*log((tableau[c].intensite_lumineuse)/255));
        }
    }
}


vector<int> graphe::trouver_chemin()
{
    int c = 0;
    bool visite[L*C];
    for(int i=0;i<L*C;i++)
    {
        visite[i]=false;
    }
    int pere[L*C];
    vector<int> chemin;
    queue<int> file;
    int file[L*C];
    for(int i=0;i<L;i++)
    {
        for(int j=0;j<C;j++)
        {
            c=get_coord(i,j);
            if(tableau[c].capacite[Source]==tableau[c].flot[Source])
            {
                return ;
            }
        }
    }
    

    
    return chemin;
    /*
    int pixel_vu;
    int c= 0;
    for(int i = 0;i<L;i++)
    {
        for(int j=0; j<C;j++)
        {
            c = get_coord(i,j);
            //pere.push(&tableau[c]);
            tableau[c].flot[4]=min(tableau[c].capacite[4],tableau[c].capacite[5]);
            tableau[c].flot[5]=min(tableau[c].capacite[4],tableau[c].capacite[5]);
            
        }
    }
    */
    

}
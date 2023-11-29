#include<iostream>
#include"graphe.h"
#include<string.h>
#include <fstream>
#include"pixel.h"
#include<queue>
#include"math.h"

#include<stdlib.h>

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


int graphe::get_voisins(int k,Direction o)
{
    switch (o) {

        case Nord:

            if (k<=C-1){

                return -1;
            }
            else{

                return k-C;

            }

            break;

        case Sud:

            if (k>=C*(L-1)){

                return -1;

            }

            else{

                return k+C;

            }

            break;

        case Est:

            if (k%C==C-1){

                return -1;

            }

            else{

                return k+1;

            }

            break;

        case Ouest:

            if (k%C==0){

                return -1;

            }

            else{

                return k-1;

            }

            break;

        default:

            cout<<"Mauvaise orientation";

            return -1;

        }
        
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
                    this->tableau[c].capacite[k]=(-(tableau[c].intensite_lumineuse)-(tableau[v].intensite_lumineuse)*(tableau[v].intensite_lumineuse))/2.0*ecart_type;
                }    
            }
            this->tableau[c].capacite[4]=(-alpha*log((255.0-tableau[c].intensite_lumineuse)/255.0));
            this->tableau[c].capacite[5]=(-alpha*log((tableau[c].intensite_lumineuse)/255.0));
        }
    }
}


// vector<int> graphe::trouver_chemin()
// {
//     int c = 0;
//     bool visite[L*C];int pere[L*C];
//     vector<int> chemin;
//     queue<int> file;
//     for(int i=0;i<L*C;i++)
//     {
//         visite[i]=false;
//         pere[i]=-1;
//     }
    
    
   
    
//     int voisin;
//     int dernier;
//     Direction d;
    
//     file.push(0);
//     while(!file.empty()){
//         //met en true le visité
//         visite[file.front()]=true;
//         if(tableau[file.front()].capacite[Puits]> tableau[file.front()].flot[Puits])
//         {
//             break;
//         }
//         for(int k=0;k<4;k++)
//         {
//             d=static_cast<Direction>(k);
//             if((d!=-1) && ((tableau[c].flot[k]<tableau[c].capacite[k])))
//             {
//                 voisin=get_voisins(file.front(),d);
//                 if(visite[voisin]==false)
//                 {
//                     file.push(voisin);
//                     pere[c]=file.front();
//                 }
                    
                
//             }
//         }
//         dernier=file.front();
//         file.pop();
//     }
//     int i=0;
//     while(dernier!=-1)
//     {
        
//         chemin[i]=dernier;
//         dernier=pere[dernier];
//         i++;
//     }

            


    
//     return chemin;
   
    

// }

vector<int> graphe::trouver_chemin(){

    vector<int> chemin;

    bool visite [L*C];

    int predeceseur [L*C];

    queue<int> file;



    Direction o;

    int temp;



    for (int i=0; i<L*C; i++){
        visite[i] = false;
        predeceseur[i] = -1;
        file.push(i);

    }



    while(!file.empty()){
        temp = file.front();
        cout << "temp : " << temp << endl;
        cout << "temp cap puit " << tableau[temp].capacite[Puits];

        if(tableau[temp].capacite[Puits]>tableau[temp].flot[Puits]){
            cout << "je suis la " << endl;
            break;
    }


    if(tableau[temp].capacite[Source]==tableau[temp].flot[Source])
        break;



    visite[temp] = true;

    for(int k = 0;k < 4;k++){

    o = static_cast<Direction>(k);

    if(tableau[temp].capacite[o] > tableau[temp].flot[o] && !visite[temp] && get_voisins(temp,o) != -1){

    file.push(get_voisins(temp,o));

    predeceseur[get_voisins(temp,o)] = temp;

    }

    }

    file.pop();

    }

    while(temp > -1){

    chemin.push_back(temp);

    temp = predeceseur[temp];

    }




    return chemin;

}

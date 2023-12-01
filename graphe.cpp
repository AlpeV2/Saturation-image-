#include<iostream>
#include<stdlib.h>
#include<string.h>
#include <fstream>
#include<queue>
#include"math.h"
#include"pixel.h"
#include"graphe.h"

using namespace std;

graphe::graphe(const char * nomFichier) 
{
    int valeurs = 0; //valeur du pixel qu'on va inseré dans le tableau d'intensité
    
    std::ifstream ifs;
    ifs.open(nomFichier);
    if(ifs.bad())
    {cout<<"Impossible d'ouvrir le fichier "<<nomFichier<<" en lecture \n"; exit(1);}
    string puits;
    
    ifs>>puits;             //caractère inutile
    ifs>>C;                 //le nombre de colonne
    ifs>>L;                 //le nombre de ligne
    ifs>>intensite_max;     //l'intesite maximum
    
    tableau=new Pixel[L*C];
    for(int i = 0;i<L*C;i++)
    {
        ifs>>valeurs;
        tableau[i].set_intensite(valeurs);      //on saisit les pixels dans le tableau de pixels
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
                cout<<tableau[i*C+j].get_intensite()<<" ";
            }
            cout<<endl;
        }

    //cout<<"je suis la "<<endl;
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
                //cout<<"Nord"<<endl;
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
                //cout<<"Sud"<<endl;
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
                //cout<<"Ouest"<<endl;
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
                //cout<<"Est"<<endl;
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
                    this->tableau[c].set_capacite((-(tableau[c].get_intensite())-(tableau[v].get_intensite())*(tableau[v].get_intensite()))/2.0*ecart_type,o);
                }    
            }
            this->tableau[c].set_capacite((-alpha*log((255.0-tableau[c].get_intensite())/255.0)),Source);
            this->tableau[c].set_capacite((-alpha*log((tableau[c].get_intensite())/255.0)),Puits);
        }
    }
}

vector<int> graphe::trouver_chemin(){

    vector<int> chemin;         //le vector du chemin a prendre
    bool visite [L*C];          //le tableau de pixel pour savoir si ils ont deja ete visite
    int predeceseur [L*C];      //le tableau de predecesseur de chaque pixels
    queue<int> file;            //la file des autres sommets a voir
    Direction o;            
    int temp;

    for (int i=0; i<L*C; i++)
    {
        visite[i] = false;
        predeceseur[i] = -1;
        if(tableau[i].get_capacite(Source)!=tableau[i].get_flot(Source))
        {
            file.push(i);
        }

    }

    while(!file.empty())
    {
        temp = file.front();
        //cout << "temp : " << temp << endl;
        //cout << "temp cas puit " << tableau[temp].get_capacite(Puits)<<endl;

        if(tableau[temp].get_capacite(Puits)>tableau[temp].get_flot(Puits))
        {
            break;
        }
    
   
    
   
    for(int k = 0;k < 4;k++)
    {

        o = static_cast<Direction>(k);
        if(tableau[temp].get_capacite(o) > tableau[temp].get_flot(o) && !visite[temp] && get_voisins(temp,o) != -1)
        {
            file.push(get_voisins(temp,o));
            predeceseur[get_voisins(temp,o)] = temp;
        }

    }
    visite[temp] = true;

    file.pop();
    }

    while(temp > -1)
    {
        chemin.push_back(temp);
        temp = predeceseur[temp];
    }
    return chemin;
}


Direction graphe::voisin_orientation (int indice_pere, int indice_fils){
    Direction d;
    int indice_potentiel;
    for (int i=0; i<4; i++){
        d = static_cast<Direction>(i);
        indice_potentiel = get_voisins(indice_pere,d);
        if(indice_potentiel == indice_fils){
            break;
        }
    }
    if (indice_potentiel != -1){
        return d;
    }
    else{
        return Source;  
    }
}

Direction graphe::inverser_coord(Direction d)
{
    switch (d)
    {
    case Nord : 
        return Sud;
        break;
    
    case Sud :
         
        return Nord;
        break;

    case Est :
         
        return Ouest;
        break;

    case Ouest :
         
        return Est;
        break;

    default:
        break;
    }
    cout<<"je retourne par default"<<endl;
    return Source;
}


double graphe::flot_arc(int p1, int p2)
{
    Direction d  = voisin_orientation(p1, p2); 
    Direction d_oppose = inverser_coord(d);
    if(d == Source)
    {
       return -1;
    }
    else
    {
       return tableau[p1].get_capacite(d) - tableau[p1].get_flot(d) + tableau[p2].get_flot(d_oppose);
    }


}




void graphe::remplir_tout_ces_flot()
{
    
    vector<int>chemin; 
    vector<double>potentiel_min;
    double minimum = 0;
    int indice_pix = 0;
    double capa_s = 0;
    double capa_p = 0;

    for(int i =0;i<9;i++)//erreur a partir du chemin 6...? pas compris
    {
        minimum = 0;
        indice_pix = 0;
        capa_s = 0;
        capa_p = 0;
        chemin = trouver_chemin();
        
        cout<<"-------chemin "<<i<<" --------"<<endl;
        if(chemin.size()==1)
        {
            //cout<<"1 seul pixel "<<endl;
            indice_pix = chemin.front();
            capa_s = tableau[indice_pix].get_capacite(Source);  
            capa_p = tableau[indice_pix].get_capacite(Puits);
            
            double mini = min(capa_p,capa_s);
            //cout<<"mini est "<<mini<<endl;
            tableau[indice_pix].set_flot(mini,Source);
            tableau[indice_pix].set_flot(mini,Puits);

            cout<<"valeur flot : "<<mini<<" chemin : "<<tableau[indice_pix].get_intensite()<<endl;

        }   
        else
        {
            capa_p = tableau[chemin.front()].get_capacite(Puits);
            capa_s = tableau[chemin.back()].get_capacite(Source);
            minimum = min(capa_p,capa_s);
            for(long unsigned int i = 0 ; i <chemin.size() -1; i++ )
            {
                potentiel_min.push_back(flot_arc(chemin[i], chemin[i+1])); 

            }
            for(long unsigned int i = 0 ; i <potentiel_min.size(); i++ )
            {
                if(potentiel_min[i]<minimum)
                {
                    minimum = potentiel_min[i];
                }

            }
            //cout<<"minimu est "<<minimum<<endl;
            for(long unsigned int i = 0;i<chemin.size();i++)
            {
                if(i==0)
                {
                    //cout<<"flot saisi dans le puits "<<minimum<<endl;
                    cout<<"valeur flot "<<minimum <<" chemin : "<<tableau[chemin[i]].get_intensite()<<endl;
                    tableau[chemin[i]].set_flot(minimum, Puits);
                }
                else if(i==chemin.size()-1)
                {
                    //cout<<"flot saisi dans la source "<<minimum<<endl;
                    cout<<"valeur flot : "<<minimum <<" chemin : "<<tableau[chemin[i]].get_intensite()<<endl;
                    tableau[chemin[i]].set_flot(minimum, Source);
                }
                else 
                {
                    tableau[chemin[i]].set_flot(minimum,voisin_orientation(i,i+1));
                    cout<<"valeur flot : "<<minimum <<" chemin : "<<tableau[chemin[i]].get_intensite()<<endl;
                }
            }

        }

    }
}
    




void graphe::remplir_flot()
{

    remplir_tout_ces_flot();

}








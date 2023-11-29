#ifndef _PIXEL_
#define _PIXEL_

enum Direction {Nord = 0, Sud  = 1, Ouest = 2, Est = 3, Source = 4, Puits = 5}; //enum des differents direction possible
const int ecart_type=25;
const int alpha=2;

class Pixel{
    
    public : 
    unsigned int intensite_lumineuse; //0 à 255
    double capacite[6];
    double flot[6];
    bool est_passe;


    Pixel();    
    void capacite_arc(Direction d);
    void flot_arc(Direction d);

    private : 



};

#endif
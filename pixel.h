#ifndef _PIXEL_
#define _PIXEL_



class Pixel{
    
    public : 
    unsigned int intensite_lumineuse; //0 à 255


    enum Direction {Nord = 0, Sud  = 1, Ouest = 2, Est = 3}; //enum des differents direction possible
    void capacite_arc();
    void flot_arc();

    private : 



};

#endif
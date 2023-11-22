#include"pixel.h"


Pixel::Pixel()
{
    intensite_lumineuse = 0;

    for(int i=0;i<6;i++)
    {
        flot[i]=0;
        capacite[i]=0;
    }
}
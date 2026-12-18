#pragma once
#include "DynArray.h"

class Cvor {
    private:
        int domacinstva = 0;        //broj domacinstava u cvoru
        DynArray<int> susjedi;      //redoslijed susjednih cvorova
        int tin = -1;               //vrijeme ulaska u cvor
        int low = -1;               //najranije vrijeme ulaska u cvor koje se moze doci preko susjeda
        int roditelj = -1;          //indeks roditeljskog cvora u dfs stablu
        int tout = -1;              //vrijeme izlaska iz cvora
        int brZgrada = 0;           //broj zgrada u cvoru
        int zbirDom = 0;            //zbir domacinstava u cvoru i svim njegovim potomcima u dfs stablu
    friend class Mreza;
};
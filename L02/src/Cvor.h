#pragma once
#include "DynArray.h"

class Cvor {
    private:
        int domacinstva = 0;
        DynArray<int> susjedi;
        int tin = -1;
        int low = -1;
        int roditelj = -1;
        int tout = -1;
        int brZgrada = 0;
        int zbirDom = 0;
    friend class Mreza;
};
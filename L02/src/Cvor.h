#pragma once
#include "DynArray.h"

class Cvor {
    private:
        int domacinstva;
        DynArray<int> susjedi;
        int tin = -1;
        int low = -1;
        int roditelj = -1;
        int tout = -1;
};
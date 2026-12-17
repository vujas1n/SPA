#pragma once
#include "Cvor.h"
#include <cstdio>
class Mreza {
    private:
        int brcv;
        int brcij;
        int rezervoar;
        Cvor* cvorovi;
        DynArray<int> redoslijed;
        int sat = 0;
    public:
        Mreza();
        ~Mreza();

        bool ucitajMrezu(FILE *f);
        bool ucitajDomacinstva(FILE *f);

        void dfs();

        void ispisiDomacinstva() const {
            for (int i = 0; i < brcv; i++)
                std::cout << i << ": " << cvorovi[i].domacinstva << std::endl;
        }

        void ispisiSusjede() const {
            for (int i = 0; i < brcv; i++) {
                std::cout << i << ":";
                for (int j = 0; j < cvorovi[i].susjedi.size(); j++)
                    std::cout << " " << cvorovi[i].susjedi.at(j);
                std::cout << std::endl;
            }
        }
};
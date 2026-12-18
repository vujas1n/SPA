#pragma once
#include "Cvor.h"
#include <cstdio>
class Mreza {
    private:
        int brcv;                   //broj cvorova
        int brcij;                  //broj cijevi
        int rezervoar;              //indeks cvorova u kojem se nalazi rezervoar
        Cvor* cvorovi;              //pokazivac na niz cvorova
        DynArray<int> redoslijed;   //redoslijed cvorova u kojima se nalaze rezervoari
        int sat = 0;                //brojac vremena za dfs
    public:
        Mreza();
        ~Mreza();

        bool ucitajMrezu(FILE *f);
        bool ucitajDomacinstva(FILE *f);

        void dfs(int u, int p);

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
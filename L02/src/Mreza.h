#pragma once
#include "Cvor.h"
#include <cstdio>
#include <algorithm>
class Mreza {
    private:
        int brcv;                   //broj cvorova
        int brcij;                  //broj cijevi
        int rezervoar;              //indeks cvorova u kojem se nalazi rezervoar
        Cvor* cvorovi;              //pokazivac na niz cvorova
        DynArray<int> redoslijed;   //redoslijed cvorova u kojima se nalaze rezervoari
        int sat = 0;                //brojac vremena za dfs

        void dfs(int u, int p);

        void ispisiStabloRekurzivno(int u, int dubina, FILE *out) const {
            for(int i=0; i<dubina; i++) fprintf(out, "  ");
            if(dubina==0) fprintf(out, "%d (rezervoar)\n", u);
            else fprintf(out, "%d\n", u);

            for(int v=0; v<brcv; v++)
                if(cvorovi[v].roditelj == u)
                    ispisiStabloRekurzivno(v, dubina+1, out);
        }
    public:
        Mreza();
        Mreza(const Mreza &other) = delete;
        ~Mreza();

        bool ucitajMrezu(FILE *f);
        bool ucitajDomacinstva(FILE *f);

        void izracunaj();

        int obradiUpit(int u, int v, FILE *f) const;

        void ispisiStablo(FILE *out) const {
            ispisiStabloRekurzivno(rezervoar, 0, out);
        }

        void ispisiMostove(FILE *out) const {
            bool prvi = true;
            fprintf(out, "Mostovi: ");
            for (int d = 0; d < brcv; d++) {
                int p = cvorovi[d].roditelj;
                if (p == -1) continue;                      // korijen nema cijev prema roditelju
                if (cvorovi[d].low > cvorovi[p].tin) {
                    if (!prvi) fprintf(out, ", ");
                    fprintf(out, "%d-%d", p, d);
                    prvi = false;
                }
            }
            if (prvi) fprintf(out, "nema");
            fprintf(out, "\n");
        }

        Mreza &operator=(const Mreza &other) = delete;
};
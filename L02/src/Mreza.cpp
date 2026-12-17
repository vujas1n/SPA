#include "Mreza.h"

Mreza::Mreza(): brcv(0), brcij(0), rezervoar(0), cvorovi(nullptr) {}

Mreza::~Mreza() {
    delete[] cvorovi;
}

bool Mreza::ucitajMrezu(FILE *f) {
    if (f == nullptr) {
        return false;
    }

    int n, m, r;
    if (fscanf(f, "%d %d %d", &n, &m, &r) != 3) return false;

    if (n <= 0 || m < 0 || r < 0 || r >= n) return false;
    brcv = n;
    brcij = m;
    rezervoar = r;

    if (brcv <= 0 || rezervoar < 0 || rezervoar >= brcv) return false;

    delete[] cvorovi;
    cvorovi = new Cvor[brcv];

    for (int i = 0; i < brcij; i++) {
        int u, v;
        if (fscanf(f, "%d %d", &u, &v) != 2) return false;
        if (u < 0 || u >= brcv || v < 0 || v >= brcv) return false;
        cvorovi[u].susjedi.add(v);
        cvorovi[v].susjedi.add(u);
    }

    for (int i = 0; i < brcv; i++) {
        cvorovi[i].susjedi.sortiraj();
    }

    return true;
}

bool Mreza::ucitajDomacinstva(FILE *f) {
    if(f == nullptr || cvorovi == nullptr) {
        return false;
    }

    if(fscanf(f, "%*[^\n]\n")!=0) return false;

    for(int i=0; i<brcv; i++) {
        int id, dom;
        if(fscanf(f, "%d, %d", &id, &dom)!=2) return false;
        if(id<0 || id>=brcv) return false;
        if(dom<0) return false;
        cvorovi[id].domacinstva = dom;
    }
    return true;
}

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
    if (fscanf(f, "%d %d %d", &n, &m, &r) != 3) return false;           //citaj cvorove, cijevi i indeks rezervoara

    if (n <= 0 || m < 0 || r < 0 || r >= n) return false;               //edge case/validity check
    brcv = n;
    brcij = m;
    rezervoar = r;

    if (brcv <= 0 || rezervoar < 0 || rezervoar >= brcv) return false;  //edge case/validity check

    delete[] cvorovi;                                                   //ako je prethodno alociran, oslobodi memoriju
    cvorovi = new Cvor[brcv];                                           //i alociraj novi niz cvorova

    for (int i = 0; i < brcij; i++) {                                   //citaj cijevi i dodaj susjede u oba smjera jer neusmjereni graf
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

    if(fscanf(f, "%*[^\n]\n")!=0) return false;                         //ignorisi prvi red

    for(int i=0; i<brcv; i++) {                                         //citaj id i broj domacinstava i dodaj u odgovarajuci cvor
        int id, dom;
        if(fscanf(f, "%d, %d", &id, &dom)!=2) return false;
        if(id<0 || id>=brcv) return false;
        if(dom<0) return false;
        cvorovi[id].domacinstva = dom;
    }
    return true;
}

void Mreza::dfs(int u, int p) {
    cvorovi[u].roditelj = p;
    cvorovi[u].tin = sat++;                                             //postavi vrijeme ulaska u cvor u
    redoslijed.add(u);                                                  //dodaj cvor u u redoslijed posjecenih cvorova
    cvorovi[u].low = cvorovi[u].tin;                                    //postavi najranije vrijeme ulaska u cvor koje se moze doci preko susjeda na vrijeme ulaska u cvor u
    cvorovi[u].brZgrada = cvorovi[u].domacinstva ? 1 : 0;               //inicijalizuj broj zgrada u cvoru u na 1 ako cvor u sadrzi zgradu, inace na 0
    cvorovi[u].zbirDom = cvorovi[u].domacinstva;                        //inicijalizuj zbir domacinstava u cvoru u i svim njegovim potomcima na broj domacinstava u cvoru u

    for(int j=0; j<cvorovi[u].susjedi.size(); j++) {                    //prolazi kroz sve susjede cvora u
        int v = cvorovi[u].susjedi.at(j);
        if(v == p) continue;                                            //preskoci roditelja
        if(cvorovi[v].tin != -1) {                                      //ako je v vec posjecen, azuriraj low vrijednost cvora u
            cvorovi[u].low = std::min(cvorovi[u].low, cvorovi[v].tin);
        } else {                                                        //ako v nije posjecen, rekurzivno pozovi dfs
            dfs(v, u);
            cvorovi[u].brZgrada += cvorovi[v].brZgrada;
            cvorovi[u].zbirDom += cvorovi[v].zbirDom;
            cvorovi[u].low = std::min(cvorovi[u].low, cvorovi[v].low);  //azuriraj low vrijednost cvora u nakon rekurzivnog poziva
        }
    }

    cvorovi[u].tout = sat;                                              //postavi vrijeme izlaska iz cvora u
}

void Mreza::izracunaj() {
    for(int i=0; i<brcv; i++) {                                         //inicijalizuj sve cvorove na pocetne vrijednosti
        cvorovi[i].tin = -1;
        cvorovi[i].low = -1;
        cvorovi[i].roditelj = -1;
        cvorovi[i].tout = -1;
        cvorovi[i].brZgrada = 0;
        cvorovi[i].zbirDom = 0;
    }
    sat = 0;
    redoslijed.clear();
    dfs(rezervoar, -1);
}

int Mreza::obradiUpit(int u, int v, FILE *out) const {
    if(out == nullptr) {
        return 0;
    }

    if(u < 0 || u >= brcv || v < 0 || v >= brcv) {                      //provjeri da li su u i v validni indeksi cvorova
        fprintf(out, "%d-%d CIJEV NE POSTOJI\n", u, v);
        return 0;
    }

    bool postoji = false;
    for(int j=0; j<cvorovi[u].susjedi.size(); j++)                      //provjeri da li postoji cijev izmedju u i v
        if(cvorovi[u].susjedi.at(j) == v) postoji = true;
    if(!postoji) {
        fprintf(out, "%d-%d CIJEV NE POSTOJI\n", u, v);
        return 0;
    }

    int d = -1;
    if(cvorovi[v].roditelj == u) d = v;                                 //provjeri da li je u roditelj cvora v
    else if(cvorovi[u].roditelj == v) d = u;                            //ili je v roditelj cvora u
    if(d == -1||cvorovi[d].low <= cvorovi[cvorovi[d].roditelj].tin) {   //ako nije, ili ako cijev nije most (low vrijednost cvora d je manja ili jednaka tin vrijednosti roditelja cvora d)
        fprintf(out, "%d-%d BEZ PREKIDA\n", u, v);
        return 1;
    }

    DynArray<int> zgrade;
    for(int i=cvorovi[d].tin; i<cvorovi[d].tout; i++) {
        int id = redoslijed.at(i);
        if(cvorovi[id].domacinstva) zgrade.add(id);                      //ako cvor sadrzi zgradu, dodaj ga u listu zgrada
    }
    zgrade.sortiraj();                                                   //sortiraj listu zgrada po indeksima

    fprintf(out, "%d-%d PREKID | zgrada: %d | domaćinstava: %d | [", u, v, cvorovi[d].brZgrada, cvorovi[d].zbirDom);
    for(int i=0; i<zgrade.size(); i++) {
        fprintf(out, "%d%s", zgrade.at(i), i+1<zgrade.size() ? ", " : "");
    }
    fprintf(out, "]\n");
    return 2;
}
#include <cstdio>
#include <iostream>
#include <string>
#include "Mreza.h"

int main() {
    std::cout<<"Unesi naziv fajla za mrezu: ";
    std::string nazivFajla;

    std::cin>>nazivFajla;
    FILE* fmr = fopen(nazivFajla.c_str(), "r");

    std::cout<<"Unesi naziv fajla za domacinstva: ";
    std::cin>>nazivFajla;
    FILE* fdo = fopen(nazivFajla.c_str(), "r");

    std::cout<<"Unesi naziv fajla za radove: ";
    std::cin>>nazivFajla;
    FILE* fra = fopen(nazivFajla.c_str(), "r");

    FILE* rez = fopen("rezultat.txt", "w");

    if (!fmr || !fdo || !fra || !rez) {
        std::cout << "Greska pri otvaranju fajlova" << std::endl;
        if (fmr) fclose(fmr);
        if (fdo) fclose(fdo);
        if (fra) fclose(fra);
        if (rez) fclose(rez);
        return 1;
    }

    Mreza mreza;
    if (!mreza.ucitajMrezu(fmr)) {
        std::cout << "Greska u mrezi" << std::endl;
        fclose(fmr); fclose(fdo); fclose(fra); fclose(rez);
        return 1;
    }
    if (!mreza.ucitajDomacinstva(fdo)) {
        std::cout << "Greska u domacinstvima" << std::endl;
        fclose(fmr); fclose(fdo); fclose(fra); fclose(rez);
        return 1;
    }

    mreza.izracunaj();

    // DFS stablo i mostovi, na konzolu i u rezultat.txt
    fputs("DFS STABLO\n", stdout);
    fputs("DFS STABLO\n", rez);
    mreza.ispisiStablo(stdout);
    mreza.ispisiStablo(rez);
    fputs("\n", stdout);
    fputs("\n", rez);
    mreza.ispisiMostove(stdout);
    mreza.ispisiMostove(rez);

    // upiti
    int q = 0;
    if (fscanf(fra, "%d", &q) != 1) q = 0;

    int brojac[3] = {0, 0, 0};   // [0] cijev ne postoji, [1] bez prekida, [2] prekid
    for (int i = 0; i < q; i++) {
        int u, v;
        if (fscanf(fra, "%d %d", &u, &v) != 2) break;
        int ishod = mreza.obradiUpit(u, v, stdout);
        mreza.obradiUpit(u, v, rez);
        brojac[ishod]++;
    }

    fprintf(stdout, "\n");
    fprintf(rez, "\n");
    fprintf(stdout, "Ukupno: prekid %d, bez prekida %d, cijev ne postoji %d.\n",
            brojac[2], brojac[1], brojac[0]);
    fprintf(rez, "Ukupno: prekid %d, bez prekida %d, cijev ne postoji %d.\n",
            brojac[2], brojac[1], brojac[0]);

    fclose(fmr);
    fclose(fdo);
    fclose(fra);
    fclose(rez);
    return 0;
}
#include <cstdio>
#include <iostream>
#include "Mreza.h"

int main() {
    std::cout << "start" << std::endl;

    FILE* fmr = fopen("mreza.txt", "r");
    std::cout << "fmr: " << (fmr ? "ok" : "NULL") << std::endl;
    if (!fmr) return 1;

    FILE* fdo = fopen("domacinstva.csv", "r");
    std::cout << "fdo: " << (fdo ? "ok" : "NULL") << std::endl;
    if (!fdo) { fclose(fmr); return 1; }

    Mreza mreza;
    bool a = mreza.ucitajMrezu(fmr);
    std::cout << "ucitajMrezu: " << a << std::endl;
    if (!a) return 1;

    bool b = mreza.ucitajDomacinstva(fdo);
    std::cout << "ucitajDomacinstva: " << b << std::endl;

    mreza.ispisiSusjede();
    mreza.ispisiDomacinstva();

    fclose(fmr);
    fclose(fdo);
    return 0;
}
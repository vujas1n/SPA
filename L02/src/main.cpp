#include <iostream>
#include <string>
#include <cstdio>
#include "Mreza.h"
#include "DynArray.h"

int main() {
    std::cout << "Unesite ime datoteke za mrezu: ";
    std::string fmreza;
    std::cin >> fmreza;
    FILE *fmr = fopen(fmreza.c_str(), "r");
    if (fmr == nullptr) {
        std::cout << "Greska pri otvaranju datoteke!" << std::endl;
        return 1;
    }

    std::cout << "Unesite ime datoteke za domacinstva: ";
    std::string fdomacinstva;
    std::cin >> fdomacinstva;
    FILE *fdo = fopen(fdomacinstva.c_str(), "r");
    if (fdo == nullptr) {
        std::cout << "Greska pri otvaranju datoteke!" << std::endl;
        fclose(fmr);
        return 1;
    }

    std::cout << "Unesite ime datoteke za radove: ";
    std::string fradovi;
    std::cin >> fradovi;
    FILE *fra = fopen(fradovi.c_str(), "r");
    if (fra == nullptr) {
        std::cout << "Greska pri otvaranju datoteke!" << std::endl;
        fclose(fmr);
        fclose(fdo);
        return 1;
    }

    

    return 0;
}
#include <iostream>
#include <cstdio>
#include "Servis.h"

int main() {
    int fileid;
    std::cout << "Odaberi datoteku za ucitavanje: \n";
    std::cout << "1. Moodle fajl\n";
    std::cout << "2. Test fajl\n";
    std::cin >> fileid;

    std::string filename = (fileid == 1) ? "prijave.txt" : "test.txt";
    FILE *file = fopen(filename.c_str(), "r");
    if (!file) {
        std::cout << "Greska pri otvaranju datoteke: " << filename << std::endl;
        return 1;
    }

    char ime[100], uredjaj[100], opis[200], datum[20], status[20];
    int id, hitnost;

    LinkedList lista;
    Stack stek;
    PriorityQueue red;

    int maxID = 0;

    while (fscanf(file, "%d;%99[^;];%99[^;];%199[^;];%19[^;];%d;%19[^;\n]", &id, ime, uredjaj, opis, datum, &hitnost, status) == 7) {
        Prijava *p = new Prijava{id, ime, uredjaj, opis, datum, hitnost, status};
        lista.append(p);
        if(p->status == "na čekanju") {
            red.enqueue(p);
        }
        if(id > maxID) {
            maxID = id;
        }
    }

    fclose(file);

    int opt;

    do {
        std::cout << "\nSERVIS\n\n" 
                << "1. Dodavanje prijave\n" 
                << "2. Obrada naredne prijave\n" 
                << "3. Ponistavanje obrade\n" 
                << "4. Pregled i pretraga\n" 
                << "5. Filtriranje prema datumima\n" 
                << "6. Pregled naredne prijave bez obrade\n"
                << "0. Izlaz\n\n";

        std::cout << "Unesite opciju: ";
        std::cin >> opt;
        std::cin.ignore(); //ocisti znak \n

        switch(opt) {
            case 1: { //dodavanje
                Prijava *p = new Prijava;
                p->id = ++maxID;
                p->status = "na čekanju";

                std::cout << "Unesite ime: ";
                std::getline(std::cin, p->ime);

                std::cout << "Unesite uredjaj: ";
                std::getline(std::cin, p->uredjaj);

                std::cout << "Unesite opis: ";
                std::getline(std::cin, p->opis);

                std::cout << "Unesite datum (gggg-mm-dd): ";
                std::getline(std::cin, p->datum);

                std::cout << "Unesite hitnost (1-10): ";
                std::cin >> p->hitnost;
                
                while(p->hitnost < 1 || p->hitnost > 10) {
                    std::cout << "Hitnost mora biti izmedju 1 i 10. Pokusajte ponovo: ";
                    std::cin >> p->hitnost;
                }

                lista.append(p);
                red.enqueue(p);
                
                std::cout << "Prijava uspjesno dodata.\n";
                break;
            }
            case 2: { //obrada naredne
                Prijava *p = red.dequeue();

                if(!p) {
                    std::cout << "Nema prijava na cekanju.\n";
                    break;
                }

                std::cout << "Obrada prijave:\n" << "ID: " << p->id << std::endl;
                p->status = "završena";
                stek.push(p);
                std::cout << "Prijava ID:" << p->id << " obradjena i premjestena u zavrsene.\n";

                break;
            }
            case 3: { //undo
                Prijava *p = stek.pop();

                if(!p) {
                    std::cout << "Nema obrada za ponistavanje.\n";
                    break;
                }

                p->status = "na čekanju";
                red.enqueue(p);
                std::cout << "Obrada prijave ID:" << p->id << " ponistena i vracena u red.\n";

                break;
            }
            case 4: { //pregled i pretraga
                int subopt;

                std::cout << "\nPREGLED I PRETRAGA\n\n";
                std::cout << "1. Sve prijave\n";
                std::cout << "2. Prijave na cekanju\n";
                std::cout << "3. Zavrsene prijave\n";
                std::cout << "4. Pretraga po ID-u\n";
                std::cout << "0. Povratak\n";

                std::cout << "Unesite opciju: ";
                std::cin >> subopt;
                std::cin.ignore(); //ocisti znak \n

                switch(subopt) {
                    case 1: {
                        std::cout << std::endl << "SVE PRIJAVE" << std::endl;
                        lista.printAll();
                        break;
                    }
                    case 2: {
                        std::cout << std::endl << "PRIJAVE NA CEKANJU" << std::endl;
                        lista.printStatus("na čekanju");
                        break;
                    }
                    case 3: {
                        std::cout << std::endl << "ZAVRSENE PRIJAVE" << std::endl;
                        lista.printStatus("završena");
                        break;
                    }
                    case 4: {
                        int searchID;
                        std::cout << "Unesite ID za pretragu: ";
                        std::cin >> searchID;
                        Prijava *p = lista.get(searchID);
                        if(p) {
                            std::cout << std::endl << "Prijava pronadjena:\n";
                            std::cout << "ID: " << p->id << std::endl;
                            std::cout << "Ime: " << p->ime << std::endl;
                            std::cout << "Uredjaj: " << p->uredjaj << std::endl;
                            std::cout << "Opis: " << p->opis << std::endl;
                            std::cout << "Datum: " << p->datum << std::endl;
                            std::cout << "Hitnost: " << p->hitnost << std::endl;
                            std::cout << "Status: " << p->status << std::endl;
                        } else {
                            std::cout << "Prijava sa ID: " << searchID << " nije pronadjena.\n";
                        }
                        break;
                    }
                    case 0: {
                        break;
                    }
                    default: {
                        std::cout << "\nNeispravna opcija, pokusajte ponovo.\n";
                    }
                }
                break;
            }
            case 5: {
                std::string startDate;
                std::string endDate;

                std::cout << "Unesite pocetni datum (gggg-mm-dd): ";
                std::cin >> startDate;
                std::cout << "Unesite krajnji datum (gggg-mm-dd): ";
                std::cin >> endDate;

                std::cout << std::endl << "PRIJAVE IZMEDJU DATUMA "<< startDate << " i " << endDate << std::endl;
                lista.filterByDate(startDate, endDate);
                break;
            }
            case 6: {
                Prijava *pr = red.peek();
                if(pr) {
                    std::cout << "Naredna prijava: \n";
                    std::cout << "ID: " << pr->id << std::endl;
                    std::cout << "Ime: " << pr->ime << std::endl;
                    std::cout << "Uredjaj: " << pr->uredjaj << std::endl;
                    std::cout << "Opis: " << pr->opis << std::endl;
                    std::cout << "Datum: " << pr->datum << std::endl;
                    std::cout << "Hitnost: " << pr->hitnost << std::endl;
                    std::cout << "Status: " << pr->status << std::endl;
                    std::cout << std::endl;
                }
                break;
            }
            case 0: {
                FILE *out = fopen(filename.c_str(), "w");
                if (!out) {
                    std::cout << "Greska pri otvaranju datoteke za upis: " << filename << std::endl;
                    return 1;
                }
                lista.saveToFile(out);
                fclose(out);
                std::cout << "Podaci sacuvani.\n";
                break;
            }
            default: {
                std::cout << "\nNeispravna opcija, pokusajte ponovo.\n";
            }
        }
    } while (opt!=0);

    return 0;
}
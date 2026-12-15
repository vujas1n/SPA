#include <iostream>
#include <cstdio>
#include "Servis.h"

/* LINKED LISTA */

LinkedList::LinkedList()
{ // konstruktor
    head = nullptr;
}

LinkedList::~LinkedList()
{
    Node *curr = head;
    while (curr != nullptr)
    {
        Node *del = curr; // temp varijabla za brisanje
        curr = curr->next;
        delete del->p; // ocisti memoriju za prijavu
        delete del;
    }
}

void LinkedList::append(Prijava *p)
{ // dodaj na kraj
    Node *novi = new Node;
    novi->p = p;
    novi->next = nullptr;

    if (!head)
    {
        head = novi;
    }
    else
    {
        Node *curr = head;
        while (curr->next != nullptr)
        {
            curr = curr->next;
        }
        curr->next = novi;
    }
}

Prijava *LinkedList::get(int id)
{ // fetchuj po id-u
    Node *curr = head;

    while (curr != nullptr)
    {
        if (curr->p->id == id)
        {
            return curr->p;
        }
        curr = curr->next;
    }

    return nullptr;
}

void LinkedList::printAll() const
{
    if (!head)
    {
        std::cout << "Lista je prazna." << std::endl;
        return;
    }
    Node *curr = head;
    while (curr != nullptr)
    { // idi kroz sve i ispisuj
        std::cout << "ID: " << curr->p->id << std::endl;
        std::cout << "Ime: " << curr->p->ime << std::endl;
        std::cout << "Uredjaj: " << curr->p->uredjaj << std::endl;
        std::cout << "Opis: " << curr->p->opis << std::endl;
        std::cout << "Datum: " << curr->p->datum << std::endl;
        std::cout << "Hitnost: " << curr->p->hitnost << std::endl;
        std::cout << "Status: " << curr->p->status << std::endl;
        std::cout << std::endl;
        curr = curr->next;
    }
}

void LinkedList::printStatus(const std::string stat) const
{
    Node *curr = head;
    while (curr != nullptr)
    {
        if (curr->p->status == stat)
        { // prodji kroz sve provjeravaj pa ispisuj ako je stat isti
            std::cout << "ID: " << curr->p->id << std::endl;
            std::cout << "Ime: " << curr->p->ime << std::endl;
            std::cout << "Uredjaj: " << curr->p->uredjaj << std::endl;
            std::cout << "Opis: " << curr->p->opis << std::endl;
            std::cout << "Datum: " << curr->p->datum << std::endl;
            std::cout << "Hitnost: " << curr->p->hitnost << std::endl;
            std::cout << "Status: " << curr->p->status << std::endl;
            std::cout << std::endl;
        }
        curr = curr->next;
    }
}

void LinkedList::filterByDate(const std::string &start, const std::string &end) const
{
    Node *sorted = nullptr; // temp lista za sortirane
    Node *curr = head;

    while (curr != nullptr)
    { // prolaz
        if (curr->p->datum >= start && curr->p->datum <= end)
        { // ako je datum u opsegu
            Node *novi = new Node;
            novi->p = curr->p;
            novi->next = nullptr;

            //identicno kao enqueue
            if (!sorted) //ako je prazan
            {
                sorted = novi;
            }
            //ako je novi manji od prvog
            else if (curr->p->datum < sorted->p->datum || (curr->p->datum == sorted->p->datum && curr->p->id < sorted->p->id))
            {
                novi->next = sorted;
                sorted = novi;
            }
            else //ubacivanje u sredinu ili na kraj
            {
                Node *temp = sorted;
                while (temp->next != nullptr && (temp->next->p->datum < curr->p->datum || (temp->next->p->datum == curr->p->datum && temp->next->p->id < curr->p->id)))
                {
                    temp = temp->next;
                }
                novi->next = temp->next;
                temp->next = novi;
            }
        }

        curr = curr->next;
    }

    curr = sorted; // ispis sortirane liste
    while (curr != nullptr)
    {
        std::cout << "ID: " << curr->p->id << std::endl;
        std::cout << "Ime: " << curr->p->ime << std::endl;
        std::cout << "Uredjaj: " << curr->p->uredjaj << std::endl;
        std::cout << "Opis: " << curr->p->opis << std::endl;
        std::cout << "Datum: " << curr->p->datum << std::endl;
        std::cout << "Hitnost: " << curr->p->hitnost << std::endl;
        std::cout << "Status: " << curr->p->status << std::endl;
        std::cout << std::endl;

        Node *del = curr;
        curr = curr->next;
        delete del; // ocisti memoriju za temp
    }
}

void LinkedList::saveToFile(FILE *file) const
{
    Node *curr = head;
    while (curr != nullptr)
    {
        fprintf(file, "%d;%s;%s;%s;%s;%d;%s\n", curr->p->id, curr->p->ime.c_str(), curr->p->uredjaj.c_str(), curr->p->opis.c_str(), curr->p->datum.c_str(), curr->p->hitnost, curr->p->status.c_str()); // c.str() konvertuje std::string u const char* jer cstdio
        curr = curr->next;
    }
}

/* STACK */

Stack::Stack()
{ // konstruktor
    head = nullptr;
}

Stack::~Stack()
{
    Node *curr = head;
    while (curr != nullptr)
    {
        Node *del = curr;
        curr = curr->next;
        delete del; // nema brisanja prijave jer je u linked listi
    }
}

void Stack::push(Prijava *p)
{ // dodaj na vrh
    Node *novi = new Node;
    novi->p = p;
    novi->next = head;
    head = novi;
}

Prijava *Stack::pop()
{ // skini s vrha
    if (!head)
    {
        std::cout << "Stek je prazan." << std::endl;
        return nullptr;
    }
    Node *del = head;
    head = head->next;
    Prijava *p = del->p; // temp prijava za vracanje
    delete del;
    return p;
}

/* PRIORITY RED */

PriorityQueue::PriorityQueue()
{ // konstruktor
    head = nullptr;
}

PriorityQueue::~PriorityQueue()
{
    Node *curr = head;
    while (curr != nullptr)
    {
        Node *del = curr;
        curr = curr->next;
        delete del; // nema brisanja prijave jer je u linked listi
    }
}

void PriorityQueue::enqueue(Prijava *p)
{ // dodaj u red po prioritetu
    Node *novi = new Node;
    novi->p = p;
    novi->next = nullptr;

    if (!head)
    { // ako je prazan red samo dodaj
        head = novi;
        return;
    }

    if (p->hitnost > head->p->hitnost || (p->hitnost == head->p->hitnost && (p->datum < head->p->datum || (p->datum == head->p->datum && p->id < head->p->id)))) { // ubaci po hitnosti datumu pa id-u
        novi->next = head;
        head = novi;
        return;
    }

    Node *curr = head; // temp za prolazak
    while (curr->next != nullptr && (curr->next->p->hitnost > p->hitnost || (curr->next->p->hitnost == p->hitnost && (curr->next->p->datum < p->datum || (curr->next->p->datum == p->datum && curr->next->p->id < p->id))))) { // dok ne nadjes mjesto za ubacivanje
        curr = curr->next;
    }

    novi->next = curr->next; // ubaci novi node
    curr->next = novi;
}

Prijava *PriorityQueue::dequeue()
{ // identicno kao pop samo za red
    if (!head)
    {
        std::cout << "Red je prazan." << std::endl;
        return nullptr;
    }
    Node *del = head;
    head = head->next;
    Prijava *p = del->p;
    delete del;
    return p;
}

Prijava *PriorityQueue::peek() const {
    if (!head) {
        std::cout << "Red je prazan." << std::endl;
        return nullptr;
    }
    return head->p;
}

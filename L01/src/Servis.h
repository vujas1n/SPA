#pragma once
#include <string>
#include <cstdio>

struct Prijava {
    int id;
    std::string ime;
    std::string uredjaj;
    std::string opis;
    std::string datum;
    int hitnost;
    std::string status;
};

class LinkedList {
    private:
        struct Node {
            Prijava *p;
            Node *next;
        };
    
        Node *head;
    public:
        LinkedList();
        ~LinkedList();

        void append(Prijava *p);
        Prijava* get(int id);
        void printAll() const;
        void printStatus(const std::string stat) const;
        void filterByDate(const std::string& start, const std::string& end) const;
        void saveToFile(FILE *file) const;
};

class Stack {
    private:
        struct Node {
            Prijava *p;
            Node *next;
        };

        Node *head;
    
    public:
        Stack();
        ~Stack();

        void push(Prijava *p);
        Prijava* pop();
};

class PriorityQueue {
    private:
        struct Node {
            Prijava *p;
            Node *next;
        };

        Node *head;

    public:
        PriorityQueue();
        ~PriorityQueue();

        void enqueue(Prijava *p);
        Prijava* dequeue();
        Prijava* peek() const;
};
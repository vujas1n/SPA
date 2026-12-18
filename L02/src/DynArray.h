#pragma once
#include <iostream>

template <typename T>
class DynArray
{
private:
    int cap;
    int len;
    T *elem;

public:
    DynArray() : cap(1), len(0), elem(new T[cap]) {}
    DynArray(int cap) : cap(cap), len(0), elem(new T[cap]) {}
    DynArray(const DynArray &other) = delete;
    ~DynArray() {
        delete[] elem;
    }

    void add(const T &val) {                            //dodavanje s prosirenjem
        if (len >= cap) {
            cap ? cap *= 2 : cap = 1;
            T *novi = new T[cap];
            for (int i = 0; i < len; i++) {
                novi[i] = elem[i];
            }
            delete[] elem;
            elem = novi;
        }
        elem[len++] = val;
    }

    int size() const {
        return len;
    }

    T &at(int id) {
        return elem[id];
    }

    const T &at(int id) const {
        return elem[id];
    }

    void sortiraj() {
        for (int i = 1; i < len; i++) {
            T kljuc = elem[i];
            int j = i - 1;
            while (j >= 0 && elem[j] > kljuc) {
                elem[j + 1] = elem[j];
                j--;
            }
            elem[j + 1] = kljuc;
        }
    }

    void clear() {
        len = 0;
    }

    DynArray &operator=(const DynArray &other) = delete;
};
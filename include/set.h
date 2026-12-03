#pragma once
#include <iostream>
#include <string>
#include <stdexcept>
#include "hashTable.h"

using namespace std;

class Set : public HashTable {
public:
    void add(const string& element) {
        insert(element, "1"); 
    }

    void remove(const string& element) {
        HashTable::remove(element);
    }

    void contains(const string& element) {
        try {
            get(element);
            cout << "Element " << element << " IS in the set!";
        } catch (...) {
            cout << "Element " << element << " IS NOT in the set!";
        }
    }

    void getAllKeys(string* out, int maxCount, int& count) const {
        hashNode* buf = new hashNode[maxCount];
        getPairs(buf, maxCount, count);
        for (int i = 0; i < count; ++i) {
            out[i] = buf[i].key;
        }
        delete[] buf;
    }

};
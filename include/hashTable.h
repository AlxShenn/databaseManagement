#pragma once
#include <iostream>
#include <string>
#include <stdexcept>
#include <cstddef>
#include "slist.h"

using namespace std;

struct hashNode {
    string key;
    string value;
};

class HashTable {
public:

    Slist<hashNode>* buckets;
    size_t capacity;
    size_t size;

    // полиномиальная хф
    // hash(str) = (str0 * p^0 + str1 * p^1 + ... + str(n-1) * p^(n-1))
    // p - простое число, str - строка, str(i) - символ (letter)
    size_t hash(const string& str) const {
        if (str.empty()) throw invalid_argument("The key cannot be empty!! (HASH ERROR)\n");

        size_t hash = 0;
        const size_t p = 37;
        for (char letter : str) {
            hash = hash * p + letter;
        }
        return hash;
    }

    size_t hashFunc(const string& key, size_t cap) const {
        return hash(key) % cap;
    }

    void rehash(size_t newCapacity) {
        Slist<hashNode>* newBuckets = new Slist<hashNode>[newCapacity];

        for (size_t i = 0; i < capacity; ++i) {
            while (!buckets[i].isEmpty()) {
                hashNode item = buckets[i].headData();
                size_t idx = hashFunc(item.key, newCapacity);
                newBuckets[idx].pushHead(item);
                buckets[i].deleteHead();
            }
        }

        delete[] buckets;
        buckets = newBuckets;
        capacity = newCapacity;
    }



    HashTable() : size(0), capacity(16) {
        buckets = new Slist<hashNode>[capacity];
    }

    ~HashTable() {
        for (size_t i = 0; i < capacity; ++i) {
            while (!(buckets[i].isEmpty())) buckets[i].deleteHead();
        }
        delete[] buckets;
    }


    void insert(const string& key, const string& value) {

        if (key.empty() || value.empty()) throw invalid_argument("Key and value needed! (INSERT ERROR)\n");

        if (size >= capacity) {
            rehash(capacity * 2);
        }

        size_t idx = hashFunc(key, capacity);
        Slist<hashNode> temp;
        bool repeatingElement = false;

        while (!(buckets[idx].isEmpty())) {
            hashNode item = buckets[idx].headData();
            buckets[idx].deleteHead();


            if (item.key == key) {
                item.value = value;
                repeatingElement = true;
            }
            temp.pushHead(item);
        }

        while (!(temp.isEmpty())) {
            buckets[idx].pushHead(temp.headData());
            temp.deleteHead();
        }

        if (!(repeatingElement)) {
            buckets[idx].pushHead(hashNode{key, value});
            size++;
        }
    }

    string get(const string& key) {
        if (key.empty()) {
            throw invalid_argument("Key cannot be empty!! (GET ERROR)\n");
        }

        size_t idx = hashFunc(key, capacity);
        Slist<hashNode> temp;
        string result;
        bool foundValue = false;

        while (!buckets[idx].isEmpty()) {
            hashNode item = buckets[idx].headData();
            buckets[idx].deleteHead();
            if (item.key == key) {
                result = item.value;
                foundValue = true;
            }
            temp.pushHead(item);
        }

        while (!temp.isEmpty()) {
            buckets[idx].pushHead(temp.headData());
            temp.deleteHead();
        }

        if (foundValue) return result;

        throw out_of_range("Couldn't find the key! (GET ERROR)\n");
    }

    void remove(const string& key) {
        if (key.empty()) {
            throw invalid_argument("The key can't be empty!! (REMOVE ERROR)\n");
        }

        size_t idx = hashFunc(key, capacity);
        Slist<hashNode> temp;
        bool removed = false;

        while (!buckets[idx].isEmpty()) {
            hashNode item = buckets[idx].headData();
            buckets[idx].deleteHead();
            if (item.key == key) {
                removed = true;
                size--;
            } else {
                temp.pushHead(item);
            }
        }

        while (!temp.isEmpty()) {
            buckets[idx].pushHead(temp.headData());
            temp.deleteHead();
        }

        if (removed == 0) throw out_of_range("Coudn't find the key!");
    }

    

    size_t getSize() const { return size; }

    void serialize(ostream& out) const {
        bool first = true;

        for (size_t i = 0; i < capacity; ++i) {
            auto curr = buckets[i].getHead();
            while (curr != nullptr) {
                if (!first) out << " ";
                out << curr->data.key << " " << curr->data.value;
                first = false;

                curr = curr->next;
            }
        }
    }

    void deserialize(istream& instream, int count) {
        for (int i = 0; i < count; ++i) {
            string k, v;
            instream >> k >> v;
            insert(k, v);
        }
    }
};
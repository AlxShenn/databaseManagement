#pragma once
#include <iostream>
#include <string>
#include <stdexcept>
#include <cstddef>
#include "slist.h"

using namespace std;

class Set {
private:
    struct setNode {
        string key;
    };

    Slist<setNode>* buckets;
    size_t capacity;
    size_t size;

    size_t hash(const string& str) const {
        if (str.empty()) {
            throw invalid_argument("The key cannot be empty!! (HASH ERROR)\n");
        }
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
        Slist<setNode>* newBuckets = new Slist<setNode>[newCapacity];

        for (size_t i = 0; i < capacity; ++i) {
            while (!(buckets[i].isEmpty())) {
                setNode item = buckets[i].headData();
                size_t idx = hashFunc(item.key, newCapacity);
                newBuckets[idx].pushHead(item);
                buckets[i].deleteHead();
            }
        }

        delete[] buckets;
        buckets = newBuckets;
        capacity = newCapacity;
    }

public:
    Set() : size(0), capacity(16) {
        buckets = new Slist<setNode>[capacity];
    }

    ~Set() {
        for (size_t i = 0; i < capacity; ++i) {
            while (!buckets[i].isEmpty()) {
                buckets[i].deleteHead();
            }
        }
        delete[] buckets;
    }



    void add(const string& element) {
        if (element.empty()) {
            throw invalid_argument("Element cannot be empty! (ADD ERROR)\n");
        }

        if (size >= capacity) {
            rehash(capacity * 2);
        }

        size_t idx = hashFunc(element, capacity);
        Slist<setNode> temp;
        bool repeatingElement = false;


        while (!buckets[idx].isEmpty()) {
            setNode item = buckets[idx].headData();
            buckets[idx].deleteHead();
            if (item.key == element) {
                repeatingElement = true;
            }
            temp.pushHead(item);
        }

        while (!temp.isEmpty()) {
            buckets[idx].pushHead(temp.headData());
            temp.deleteHead();
        }

        if (!repeatingElement) {
            buckets[idx].pushHead(setNode{element});
            size++; }
    }

    void remove(const string& element) {
        if (element.empty()) {
            throw invalid_argument("Element cannot be empty! (REMOVE ERROR)\n");
        }

        size_t idx = hashFunc(element, capacity);
        Slist<setNode> temp;
        bool removed =false;

        while (!buckets[idx].isEmpty()) {
            setNode item = buckets[idx].headData();
            buckets[idx].deleteHead();
            if (item.key == element) {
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

        if (!removed) {
            throw out_of_range("Couldn't find the element! (REMOVE ERROR)\n");
        }
    }

    bool contains(const string& element) {
        if (element.empty()) {
            throw invalid_argument("Element cannot be empty! (CONTAINS ERROR)\n");
        }

        size_t idx = hashFunc(element, capacity);
        Slist<setNode> temp;
        bool found = false;

        while (!buckets[idx].isEmpty()) {
            setNode item = buckets[idx].headData();
            buckets[idx].deleteHead();
            if (item.key == element) {
                found = true;
            }
            temp.pushHead(item);
        }

        while (!temp.isEmpty()) {
            buckets[idx].pushHead(temp.headData());
            temp.deleteHead();
        }

        return found;
    }

    size_t getSize() const { return size; }

    void serialize(ostream& out) const {
        bool first = true;
        
        for (size_t i = 0; i < capacity; ++i) {
            auto curr = buckets[i].getHead();
            while (curr != nullptr) {
                if (!first) out << " ";
                out << curr->data.key;
                first = false;

                curr = curr->next;
            }
        }
    }

    void deserialize(std::istream& in, int count) {
        for (int i = 0; i < count; ++i) {
            std::string element;
            in >> element;
            add(element);
        }
    }
};
#pragma once
#include <iostream>
#include <stdexcept>

using namespace std;

template <typename T>
class Queue {
private:
    struct Node {
        T data;
        Node* next;
    };
    Node* head;
    Node* tail;
    
public: 
    Queue() : head(nullptr), tail(nullptr) {}
    
    ~Queue() { 
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        tail = nullptr;
    }

    void push(const T& value) {
        Node* newNode = new Node{value, nullptr};
        if (!tail) {
            head = tail = newNode;
            return;
        }
        tail->next = newNode;
        tail = newNode;
    }

    void pop(T& valueOut) {
        if (head == nullptr) {
            throw out_of_range("Queue is already empty! \n");
        }
        
        valueOut = head->data;
        Node* temp = head;
        head = head->next;
        if (!head) tail = nullptr;
        delete temp;
    }

    bool isEmpty() const { return head == nullptr; }

    void getAll(T* out, int maxCount, int& count) const {
        count = 0;
        Node* current = head;
        while (current && count < maxCount) {
            out[count++] = current->data;
            current = current->next;
        }
    }
};
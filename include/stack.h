#pragma once
#include <iostream>

using namespace std;

template<typename T>

class Stack {
private:
    struct Node {
        T data;
        Node* next;
    };
    Node* head;

public:
    Stack() : head(nullptr) {}

    ~Stack() { 
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void stackPush( const T value ) {
        Node* newNode = new Node{value, head};
        head = newNode;
    }

    void stackPop( T& valueOut) {
        if (head == nullptr) {
            throw out_of_range("Stack is already empty! \n");
        }

        valueOut = head->data;
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    bool stackIsEmpty() const { return head==nullptr; }

    void getAll(T* out, int maxCount, int& count) const {
        count = 0;
        Node* current = head;
        while (current && count < maxCount) {
            out[count++] = current->data;
            current = current->next;
        }
    }
};
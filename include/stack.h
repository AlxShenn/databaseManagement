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

    int getSize() const {
        int count = 0;
        Node* curr = head;
        while (curr) { ++count; curr = curr->next; }
        return count;
    }

     void serialize(ostream& out) const {
        bool first = true;
        Node* curr = head;
        while (curr != nullptr) {
            if (!first) out << " ";
            out << curr->data;
            first = false;

            curr = curr->next;
        }
    }

    void deserialize(std::istream& in, int count) {
        for (int i = 0; i < count; ++i) {
            T element;
            in >> element;
            stackPush(element);
        }
    }
};
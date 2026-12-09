#pragma once

using namespace std;

template <typename T>
class Slist {
private:
    struct Node {
        T data;
        Node* next;
        
        Node(const T& value, Node* nextNode) : data(value), next(nextNode) {}
    };
    Node* head;

public:
    Slist() : head(nullptr) {}
    ~Slist() {
        while (head) {
            Node* temp = head;
            head= head->next;
            delete temp;
        }
    }

    void pushHead(const T& value) {
        Node* newNode = new Node{value, head};
        head = newNode;
    }

    void pushTail(const T& value) {
        if (!head) {
            pushHead(value);
            return;
        }
        Node* current = head;
        while (current->next) current = current->next;
        current->next = new Node{value, nullptr};
    }

    void pushAfter(const T& target, const T& value) {
        Node* current = head;
        while (current && current->data != target) current = current->next;
        if (current) {
            current->next = new Node{value, current->next};
        }
    }

    void pushBefore(const T& target, const T& value) {
        if (!head) return;
        if (head->data == target) {
            pushHead(value);
            return;
        }
        Node* current = head;
        while (current->next && current->next->data != target) current = current->next;
        if (current->next) {
            current->next = new Node{value, current->next};
        }
    }

    void deleteHead() {
        if (!head) return;
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    void deleteTail() {
        if (!head) return;
        if (!head->next) {
        deleteHead();
            return;
        }
        Node* current = head;
        while (current->next->next) current = current->next;
        delete current->next;
        current->next = nullptr;
    }

    void deleteAfter(const T& target) {
        Node* current = head;
        while (current && current->data != target) current = current->next;
        if (current && current->next) {
            Node* temp = current->next;
            current->next = temp->next;
            delete temp;
        }
    }

    void deleteBefore(const T& target) {
        if (!head || !head->next) return;
        if (head->next->data == target) {
            deleteHead();
            return;
        }
        Node* current = head;
        while (current->next->next && current->next->next->data != target) {
            current = current->next;
        }   
        if (current->next->next) {
            Node* temp = current->next;
            current->next = temp->next;
            delete temp;
        }
    }

    void deleteValue(const T& value) {
        if (!head) return;
        if (head->data == value) {
            deleteHead();
            return;
        }
        Node* current = head;
        while (current->next && current->next->data != value) current = current->next;
        if (current->next) {
            Node* temp = current->next;
            current->next = temp->next;
            delete temp;
        }
    }

    bool find(const T& value) const {
        Node* current = head;
        while (current) {
            if (current->data == value) return true;
            current = current->next;
        }
        return false;
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    T headData() const {
        if (!head) throw "List is empty!!";
        return head->data;
    }

    void getAll(T* out, int maxCount, int& count) const {
        count = 0;
        Node* current = head;
        while (current && count < maxCount) {
            out[count++] = current->data;
            current = current->next;
        }
    }
};

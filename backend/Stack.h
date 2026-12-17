// Stack.h  -  LIFO Stack (built with linked nodes) for the issue history.
//            The most recently issued book is on top.
#ifndef STACK_H
#define STACK_H

#include "Book.h"

struct StackNode {
    Book* data;
    StackNode* next;
    StackNode(Book* p) { data = p; next = nullptr; }
};

class Stack {
private:
    StackNode* top;
    int count;

public:
    Stack() { top = nullptr; count = 0; }

    bool isEmpty() { return top == nullptr; }
    int size() { return count; }

    // Put on top  -  O(1)
    void push(Book* p) {
        StackNode* node = new StackNode(p);
        node->next = top;
        top = node;
        count++;
    }

    // Take from top  -  O(1)
    Book* pop() {
        if (isEmpty()) return nullptr;
        StackNode* temp = top;
        Book* p = temp->data;
        top = top->next;
        delete temp;
        count--;
        return p;
    }

    // Top to bottom = newest to oldest
    string toJSON() {
        string json = "[";
        StackNode* cur = top;
        while (cur != nullptr) {
            json += cur->data->toJSON();
            if (cur->next != nullptr) json += ",";
            cur = cur->next;
        }
        return json + "]";
    }

    ~Stack() { while (!isEmpty()) pop(); }
};

#endif

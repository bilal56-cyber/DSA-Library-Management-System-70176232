// Queue.h  -  FIFO Queue (built with linked nodes) for the book issue-request line
//            First request to arrive is the first one to be issued.
#ifndef QUEUE_H
#define QUEUE_H

#include "Book.h"

struct QueueNode {
    Book* data;
    QueueNode* next;
    QueueNode(Book* p) { data = p; next = nullptr; }
};

class Queue {
private:
    QueueNode* front;
    QueueNode* rear;
    int count;

public:
    Queue() { front = rear = nullptr; count = 0; }

    bool isEmpty() { return front == nullptr; }
    int size() { return count; }

    // Add to the REAR  -  O(1)
    void enqueue(Book* p) {
        QueueNode* node = new QueueNode(p);
        if (rear == nullptr) {
            front = rear = node;
        } else {
            rear->next = node;
            rear = node;
        }
        count++;
    }

    // Remove from the FRONT  -  O(1)
    Book* dequeue() {
        if (isEmpty()) return nullptr;
        QueueNode* temp = front;
        Book* p = temp->data;
        front = front->next;
        if (front == nullptr) rear = nullptr;
        delete temp;
        count--;
        return p;
    }

    Book* peek() { return isEmpty() ? nullptr : front->data; }

    string toJSON() {
        string json = "[";
        QueueNode* cur = front;
        while (cur != nullptr) {
            json += cur->data->toJSON();
            if (cur->next != nullptr) json += ",";
            cur = cur->next;
        }
        return json + "]";
    }

    ~Queue() { while (!isEmpty()) dequeue(); }   // books are owned by the LinkedList
};

#endif

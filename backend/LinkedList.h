// LinkedList.h  -  Singly Linked List that stores ALL book records
#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "Book.h"

// One box (node) of the linked list
struct ListNode {
    Book* data;
    ListNode* next;
    ListNode(Book* p) { data = p; next = nullptr; }
};

class LinkedList {
private:
    ListNode* head;
    ListNode* tail;   // keeping a tail makes inserting at the end O(1)
    int count;

public:
    LinkedList() { head = tail = nullptr; count = 0; }

    // Insert a new book at the END of the list
    void insert(Book* p) {
        ListNode* node = new ListNode(p);
        if (head == nullptr) {
            head = tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
        count++;
    }

    // Linear search by ID  -  O(n)
    Book* findById(int id) {
        ListNode* cur = head;
        while (cur != nullptr) {
            if (cur->data->getId() == id) return cur->data;
            cur = cur->next;
        }
        return nullptr;
    }

    int size() { return count; }
    ListNode* getHead() { return head; }

    // Traverse the whole list and build a JSON array
    string toJSON() {
        string json = "[";
        ListNode* cur = head;
        while (cur != nullptr) {
            json += cur->data->toJSON();
            if (cur->next != nullptr) json += ",";
            cur = cur->next;
        }
        return json + "]";
    }

    // Destructor: free every node AND the book objects (the list owns them)
    ~LinkedList() {
        ListNode* cur = head;
        while (cur != nullptr) {
            ListNode* nxt = cur->next;
            delete cur->data;
            delete cur;
            cur = nxt;
        }
    }
};

#endif

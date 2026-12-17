// Library.h  -  The main class that uses all the data structures together.
//             It also saves/loads records to a text file (file handling).
#ifndef LIBRARY_H
#define LIBRARY_H

#include "LinkedList.h"
#include "Queue.h"
#include "Stack.h"
#include "BST.h"
#include <fstream>
#include <sstream>

class Library {
private:
    LinkedList records;     // all books in the library
    Queue requestLine;      // books requested for issue, first come first served
    Stack history;          // issued books, newest on top
    BST titleTree;          // books sorted / searchable by title
    int nextId;
    string fileName;

    // '|' separates fields in the file, so remove it from user text
    static string clean(string s) {
        for (char& c : s) if (c == '|' || c == '\n' || c == '\r') c = ' ';
        return s;
    }

    // Puts a book into every structure it belongs to
    void addToStructures(Book* b) {
        records.insert(b);
        titleTree.insert(b);
        if (b->getStatus() == "Requested") requestLine.enqueue(b);
        else if (b->getStatus() == "Issued") history.push(b);
        if (b->getId() >= nextId) nextId = b->getId() + 1;
    }

public:
    Library(string file) {
        nextId = 1;
        fileName = file;
        loadFromFile();
    }

    // ---------- main operations ----------
    Book* addBook(string title, string author, string category) {
        Book* b = new Book(nextId, clean(title), clean(author), clean(category));
        addToStructures(b);
        saveToFile();
        return b;
    }

    // A member asks for a book: it goes to the back of the request queue
    Book* requestBook(int id, string& error) {
        Book* b = records.findById(id);
        if (b == nullptr) { error = "No book with this ID"; return nullptr; }
        if (b->getStatus() != "Available") { error = "This book is not available"; return nullptr; }
        b->setStatus("Requested");
        requestLine.enqueue(b);
        saveToFile();
        return b;
    }

    // Librarian issues the book at the front of the queue
    Book* issueNext() {
        Book* b = requestLine.dequeue();
        if (b == nullptr) return nullptr;
        b->setStatus("Issued");
        history.push(b);
        saveToFile();
        return b;
    }

    // The most recently issued book (top of the stack) is returned
    Book* returnLast() {
        Book* b = history.pop();
        if (b == nullptr) return nullptr;
        b->setStatus("Available");
        saveToFile();
        return b;
    }

    // ---------- data for the web page ----------
    string allBooksJSON()            { return records.toJSON(); }
    string queueJSON()               { return requestLine.toJSON(); }
    string historyJSON()             { return history.toJSON(); }
    string sortedJSON()              { return titleTree.sortedJSON(); }
    string searchTitle(string title) { return titleTree.searchByTitle(title); }
    Book* searchId(int id)           { return records.findById(id); }

    string statsJSON() {
        return "{\"total\":" + to_string(records.size()) +
               ",\"requested\":" + to_string(requestLine.size()) +
               ",\"issued\":" + to_string(history.size()) +
               ",\"treeHeight\":" + to_string(titleTree.height()) + "}";
    }

    // ---------- file handling ----------
    // Format of each line:  id|title|author|category|status
    void saveToFile() {
        ofstream out(fileName);
        // Walk the linked list so the order of adding is kept
        for (ListNode* cur = records.getHead(); cur != nullptr; cur = cur->next) {
            Book* b = cur->data;
            out << b->getId() << "|" << b->getTitle() << "|" << b->getAuthor() << "|"
                << b->getCategory() << "|" << b->getStatus() << "\n";
        }
    }

    void loadFromFile() {
        ifstream in(fileName);
        if (!in) return;                 // no file yet = first run
        string line;
        while (getline(in, line)) {
            stringstream ss(line);
            string id, title, author, category, status;
            if (getline(ss, id, '|') && getline(ss, title, '|') && getline(ss, author, '|') &&
                getline(ss, category, '|') && getline(ss, status)) {
                try {
                    addToStructures(new Book(stoi(id), title, author, category, status));
                } catch (...) { /* skip a broken line */ }
            }
        }
    }
};

#endif

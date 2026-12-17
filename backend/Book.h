// Book.h  -  The basic data object (OOP: class, encapsulation, constructor)
#ifndef BOOK_H
#define BOOK_H

#include <string>
using namespace std;

class Book {
private:
    int id;
    string title;
    string author;
    string category;
    string status;   // "Available", "Requested" or "Issued"

public:
    Book(int id, string title, string author, string category, string status = "Available") {
        this->id = id;
        this->title = title;
        this->author = author;
        this->category = category;
        this->status = status;
    }

    // Getters
    int getId() const          { return id; }
    string getTitle() const    { return title; }
    string getAuthor() const   { return author; }
    string getCategory() const { return category; }
    string getStatus() const   { return status; }

    // Setter
    void setStatus(string s)   { status = s; }

    // Convert this book into a JSON object so the web page can read it
    string toJSON() const {
        return "{\"id\":" + to_string(id) +
               ",\"title\":\"" + escape(title) + "\"" +
               ",\"author\":\"" + escape(author) + "\"" +
               ",\"category\":\"" + escape(category) + "\"" +
               ",\"status\":\"" + status + "\"}";
    }

private:
    // Makes text safe to put inside JSON quotes
    static string escape(const string& s) {
        string out;
        for (char c : s) {
            if (c == '"' || c == '\\') out += '\\';
            if (c == '\n' || c == '\r') continue;
            out += c;
        }
        return out;
    }
};

#endif

// main.cpp  -  Small web server. The HTML page talks to these URLs with fetch().
//
// Build (Linux / Mac):  g++ -std=c++17 main.cpp -o server -pthread
// Build (Windows):      g++ -std=c++17 main.cpp -o server.exe -lws2_32
// Run, then open:       http://localhost:8080

#include "httplib.h"     // single-file HTTP library (cpp-httplib)
#include "Library.h"
#include <iostream>

const string JSON = "application/json";

int main() {
    Library library("books.txt");
    httplib::Server server;

    // Handle one request at a time, so two requests never change the lists together
    server.new_task_queue = [] { return new httplib::ThreadPool(1); };
    server.set_keep_alive_max_count(1);   // close each connection so the next request isn't blocked

    // Serve the frontend files (index.html, style.css, script.js)
    server.set_mount_point("/", "../frontend");

    // GET /api/books  -> every book (Linked List traversal)
    server.Get("/api/books", [&](const httplib::Request&, httplib::Response& res) {
        res.set_content(library.allBooksJSON(), JSON);
    });

    // GET /api/sorted  -> books A-Z by title (BST in-order traversal)
    server.Get("/api/sorted", [&](const httplib::Request&, httplib::Response& res) {
        res.set_content(library.sortedJSON(), JSON);
    });

    // GET /api/queue  -> issue-request line (Queue)
    server.Get("/api/queue", [&](const httplib::Request&, httplib::Response& res) {
        res.set_content(library.queueJSON(), JSON);
    });

    // GET /api/history  -> issued books, newest first (Stack)
    server.Get("/api/history", [&](const httplib::Request&, httplib::Response& res) {
        res.set_content(library.historyJSON(), JSON);
    });

    // GET /api/stats  -> counters for the dashboard
    server.Get("/api/stats", [&](const httplib::Request&, httplib::Response& res) {
        res.set_content(library.statsJSON(), JSON);
    });

    // GET /api/search?title=Java   (BST search)
    // GET /api/search?id=3         (Linked List search)
    server.Get("/api/search", [&](const httplib::Request& req, httplib::Response& res) {
        if (req.has_param("id")) {
            Book* b = nullptr;
            try { b = library.searchId(stoi(req.get_param_value("id"))); } catch (...) {}
            res.set_content(b ? "[" + b->toJSON() + "]" : "[]", JSON);
        } else {
            res.set_content(library.searchTitle(req.get_param_value("title")), JSON);
        }
    });

    // POST /api/add   body: title=..&author=..&category=..
    server.Post("/api/add", [&](const httplib::Request& req, httplib::Response& res) {
        string title = req.get_param_value("title");
        string author = req.get_param_value("author");
        string category = req.get_param_value("category");

        if (title.empty() || author.empty() || category.empty()) {
            res.status = 400;
            res.set_content("{\"error\":\"Please enter a valid title, author and category\"}", JSON);
            return;
        }
        Book* b = library.addBook(title, author, category);
        res.set_content(b->toJSON(), JSON);
    });

    // POST /api/request   body: id=..  -> enqueue the book in the request line
    server.Post("/api/request", [&](const httplib::Request& req, httplib::Response& res) {
        int id = 0;
        try { id = stoi(req.get_param_value("id")); } catch (...) {}
        string error;
        Book* b = library.requestBook(id, error);
        if (b == nullptr) {
            res.status = 400;
            res.set_content("{\"error\":\"" + error + "\"}", JSON);
            return;
        }
        res.set_content(b->toJSON(), JSON);
    });

    // POST /api/issue  -> dequeue next request, push onto history stack
    server.Post("/api/issue", [&](const httplib::Request&, httplib::Response& res) {
        Book* b = library.issueNext();
        if (b == nullptr) {
            res.status = 400;
            res.set_content("{\"error\":\"No requests are waiting\"}", JSON);
            return;
        }
        res.set_content(b->toJSON(), JSON);
    });

    // POST /api/return  -> pop the last issued book from the stack
    server.Post("/api/return", [&](const httplib::Request&, httplib::Response& res) {
        Book* b = library.returnLast();
        if (b == nullptr) {
            res.status = 400;
            res.set_content("{\"error\":\"No issued books to return\"}", JSON);
            return;
        }
        res.set_content(b->toJSON(), JSON);
    });

    cout << "Library server running at http://localhost:8080" << endl;
    server.listen("0.0.0.0", 8080);
    return 0;
}

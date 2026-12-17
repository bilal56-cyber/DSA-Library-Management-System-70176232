# Library Management System
Data Structures project. **Real-life problem:** a library keeps a record of all its books,
members request books in a line, the librarian issues them, the issue history is kept, and
books can be searched by title or ID.

- **Frontend (GUI):** HTML + CSS + JavaScript (`frontend/`)
- **Backend:** C++ (`backend/`), a small web server built with the single-file library
  [cpp-httplib](https://github.com/yhirose/cpp-httplib) (`httplib.h`, already included)

## How to run
```bash
cd backend
# Linux / Mac
g++ -std=c++17 main.cpp -o server -pthread
./server
# Windows (MinGW)
g++ -std=c++17 main.cpp -o server.exe -lws2_32
server.exe
```
Open **http://localhost:8080** in a browser. Start the server from inside the `backend`
folder, because it loads the page from `../frontend`.
Books are saved in `backend/books.txt` and loaded again the next time it starts.

## Data structures used
| Structure | File | Used for | Main operations |
|---|---|---|---|
| Singly Linked List | `LinkedList.h` | All book records, in the order they were added | insert at end O(1), search by ID O(n), traversal |
| Queue (linked) | `Queue.h` | Issue requests, first come first served | enqueue O(1), dequeue O(1) |
| Stack (linked) | `Stack.h` | Issue history, newest on top | push O(1), pop O(1) |
| Binary Search Tree | `BST.h` | Search by title, A to Z listing | insert, search O(log n) average, in-order traversal (recursion) |

**Flow:** *Add book* goes into the Linked List and the BST (status Available).
*Request book* enqueues it (status Requested). *Issue next* dequeues the front request,
marks the book Issued, and pushes it onto the Stack. *Return last book* pops the Stack
and marks the book Available again.

## OOP and programming fundamentals
- **Classes and objects:** `Book`, `LinkedList`, `Queue`, `Stack`, `BST`, `Library`
- **Encapsulation:** private data members with public getters and setters
- **Constructors and destructors:** destructors free all nodes (dynamic memory with `new` / `delete`)
- **Composition:** `Library` contains one of each data structure
- **Pointers, structs, loops, recursion** (BST), **file handling** (`fstream`), **input validation**

## API (what the page calls)
| Method | URL | Does |
|---|---|---|
| GET | `/api/books` | Linked List traversal |
| GET | `/api/sorted` | BST in-order (A to Z) |
| GET | `/api/queue` | Request queue |
| GET | `/api/history` | History stack |
| GET | `/api/search?title=Java` or `?id=3` | BST / Linked List search |
| GET | `/api/stats` | Counts and tree height |
| POST | `/api/add` (title, author, category) | Add a book |
| POST | `/api/request` (id) | Enqueue a request |
| POST | `/api/issue` | Dequeue and push |
| POST | `/api/return` | Pop from the stack |

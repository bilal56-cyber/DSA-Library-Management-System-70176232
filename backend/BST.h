// BST.h  -  Binary Search Tree keyed by book TITLE.
//          * Search by title in O(log n) on average
//          * In-order traversal gives books in alphabetical order
#ifndef BST_H
#define BST_H

#include "Book.h"
#include <algorithm>

struct TreeNode {
    Book* data;
    TreeNode* left;
    TreeNode* right;
    TreeNode(Book* p) { data = p; left = right = nullptr; }
};

class BST {
private:
    TreeNode* root;

    // Compare titles without caring about capital letters
    static string lower(string s) {
        transform(s.begin(), s.end(), s.begin(), ::tolower);
        return s;
    }

    // ---------- recursive helpers ----------
    TreeNode* insert(TreeNode* node, Book* p) {
        if (node == nullptr) return new TreeNode(p);
        if (lower(p->getTitle()) < lower(node->data->getTitle()))
            node->left = insert(node->left, p);
        else
            node->right = insert(node->right, p);   // equal titles go right
        return node;
    }

    // Collects EVERY book with this title (there can be duplicates)
    void search(TreeNode* node, const string& key, string& json) {
        if (node == nullptr) return;
        string name = lower(node->data->getTitle());
        if (key < name) {
            search(node->left, key, json);
        } else if (key > name) {
            search(node->right, key, json);
        } else {
            if (json.size() > 1) json += ",";
            json += node->data->toJSON();
            search(node->right, key, json);         // duplicates are on the right
        }
    }

    void inorder(TreeNode* node, string& json) {
        if (node == nullptr) return;
        inorder(node->left, json);
        if (json.size() > 1) json += ",";
        json += node->data->toJSON();
        inorder(node->right, json);
    }

    int height(TreeNode* node) {
        if (node == nullptr) return 0;
        return 1 + max(height(node->left), height(node->right));
    }

    void destroy(TreeNode* node) {
        if (node == nullptr) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BST() { root = nullptr; }

    void insert(Book* p)         { root = insert(root, p); }
    int height()                    { return height(root); }

    string searchByTitle(string name) {
        string json = "[";
        search(root, lower(name), json);
        return json + "]";
    }

    string sortedJSON() {
        string json = "[";
        inorder(root, json);
        return json + "]";
    }

    ~BST() { destroy(root); }       // books are owned by the LinkedList
};

#endif

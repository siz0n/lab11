#pragma once
#include <string>
#include <sstream>

struct AVLNode {
    std::string val;
    AVLNode* left;
    AVLNode* right;
    int height;
    AVLNode(const std::string& v) : val(v), left(nullptr), right(nullptr), height(1) {}
};

struct AVLTree {
    AVLNode* root;
    AVLTree();
    ~AVLTree();
    void clear(AVLNode* n);
    int heightNode(AVLNode* n);
    int balance(AVLNode* n);
    AVLNode* rightRotate(AVLNode* y);
    AVLNode* leftRotate(AVLNode* x);
    AVLNode* insert(AVLNode* n, const std::string& v);
    void insert(const std::string& v);
    AVLNode* remove(AVLNode* n, const std::string& key);
    void remove(const std::string& key);
    bool find(AVLNode* n, const std::string& v);
    bool find(const std::string& v);
    void printRec(AVLNode* n, int d);
    void print();
    std::string serialize() const;
    void serializeRec(std::ostringstream& oss, AVLNode* n) const;
    AVLNode* deserializeRec(std::istringstream& iss);
    void deserialize(const std::string& s);
};
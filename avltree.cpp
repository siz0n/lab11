#include "avltree.h"
#include <iostream>
#include <sstream>
#include <algorithm>

using namespace std;

AVLTree::AVLTree() : root(nullptr) {}
AVLTree::~AVLTree() { clear(root); }

void AVLTree::clear(AVLNode* n) {
    if (!n) return;
    clear(n->left);
    clear(n->right);
    delete n;
}

int AVLTree::heightNode(AVLNode* n) { return n ? n->height : 0; }
int AVLTree::balance(AVLNode* n) { return n ? heightNode(n->left) - heightNode(n->right) : 0; }

AVLNode* AVLTree::rightRotate(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;
    x->right = y;
    y->left = T2;
    y->height = max(heightNode(y->left), heightNode(y->right)) + 1;
    x->height = max(heightNode(x->left), heightNode(x->right)) + 1;
    return x;
}

AVLNode* AVLTree::leftRotate(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = max(heightNode(x->left), heightNode(x->right)) + 1;
    y->height = max(heightNode(y->left), heightNode(y->right)) + 1;
    return y;
}

AVLNode* AVLTree::insert(AVLNode* n, const string& v) {
    if (!n) return new AVLNode(v);
    if (v < n->val) n->left = insert(n->left, v);
    else if (v > n->val) n->right = insert(n->right, v);
    else return n;
    n->height = 1 + max(heightNode(n->left), heightNode(n->right));
    int b = balance(n);
    // Left Left
    if (b > 1 && v < n->left->val) return rightRotate(n);
    // Right Right
    if (b < -1 && v > n->right->val) return leftRotate(n);
    // Left Right
    if (b > 1 && v > n->left->val) {
        n->left = leftRotate(n->left);
        return rightRotate(n);
    }
    // Right Left
    if (b < -1 && v < n->right->val) {
        n->right = rightRotate(n->right);
        return leftRotate(n);
    }
    return n;
}

void AVLTree::insert(const string& v) { root = insert(root, v); }

AVLNode* AVLTree::remove(AVLNode* root, const string& key) {
    if (!root) return root;
    if (key < root->val) root->left = remove(root->left, key);
    else if (key > root->val) root->right = remove(root->right, key);
    else {
        if ((!root->left) || (!root->right)) {
            AVLNode* temp = root->left ? root->left : root->right;
            if (!temp) {
                temp = root;
                root = nullptr;
            } else *root = *temp;
            delete temp;
        } else {
            AVLNode* temp = root->right;
            while (temp->left) temp = temp->left;
            root->val = temp->val;
            root->right = remove(root->right, temp->val);
        }
    }
    if (!root) return root;
    // Обновление высоты
    root->height = 1 + max(heightNode(root->left), heightNode(root->right));
    int b = balance(root);
    // LL
    if (b > 1 && balance(root->left) >= 0) return rightRotate(root);
    // LR
    if (b > 1 && balance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    // RR
    if (b < -1 && balance(root->right) <= 0) return leftRotate(root);
    // RL
    if (b < -1 && balance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }
    return root;
}

void AVLTree::remove(const string& key) {
    root = remove(root, key);
}

bool AVLTree::find(AVLNode* n, const string& v) {
    if (!n) return false;
    if (v == n->val) return true;
    if (v < n->val) return find(n->left, v);
    else return find(n->right, v);
}

bool AVLTree::find(const string& v) { return find(root, v); }

void AVLTree::printRec(AVLNode* n, int d) {
    if (!n) return;
    printRec(n->right, d+1);
    for(int i=0;i<d;++i) cout<<"  ";
    cout<<n->val<<"\n";
    printRec(n->left, d+1);
}

void AVLTree::print() { printRec(root, 0); }


void AVLTree::serializeRec(ostringstream& oss, AVLNode* n) const {
    if (!n) {
        oss << "#\n";
        return;
    }
    oss << n->val << "\n";
    serializeRec(oss, n->left);
    serializeRec(oss, n->right);
}

string AVLTree::serialize() const {
    ostringstream oss;
    serializeRec(oss, root);
    return oss.str();
}

AVLNode* AVLTree::deserializeRec(istringstream& iss) {
    string line;
    if (!getline(iss, line))
        return nullptr;
    if (line == "#")
        return nullptr;
    AVLNode* n = new AVLNode(line);
    n->left = deserializeRec(iss);
    n->right = deserializeRec(iss);
    n->height = 1 + max(heightNode(n->left), heightNode(n->right));
    return n;
}

void AVLTree::deserialize(const string& s) {
    clear(root); root = nullptr;
    istringstream iss(s);
    root = deserializeRec(iss);
}
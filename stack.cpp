#include "stack.h"
#include <iostream>
#include <sstream>
#include <stdexcept>

using namespace std;

Stack::Stack() : top(nullptr) {}
Stack::~Stack() { while(top) { StackNode* t=top; top=top->next; delete t; } }
void Stack::push(const string& v) {
    StackNode* n = new StackNode(v);
    n->next = top;
    top = n;
}
string Stack::pop() {
    if (!top) throw out_of_range("pop");
    string v = top->val;
    StackNode* t = top;
    top = top->next;
    delete t;
    return v;
}
void Stack::print() const {
    StackNode* cur = top;
    cout << "[";
    while(cur) {
        cout << cur->val;
        if(cur->next) cout << ", ";
        cur = cur->next;
    }
    cout << "]\n";
}
string Stack::serialize() const {
    ostringstream oss;
    StackNode* cur = top;
    while(cur) {
        oss << cur->val << "\n";
        cur = cur->next;
    }
    return oss.str();
}
void Stack::deserialize(const string& s) {
    while(top) { StackNode* t=top; top=top->next; delete t; }
    top = nullptr;
    istringstream iss(s);
    string line;
    string lines[256]; int n=0;
    while(getline(iss, line)) if (!line.empty()) lines[n++] = line;
    for(int i=n-1;i>=0;--i) push(lines[i]);
}
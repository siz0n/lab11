#include "list.h"
#include <iostream>
#include <sstream>

using namespace std;

List::List() : head(nullptr), tail(nullptr) {}
List::~List() { while(head) { LNode* t=head; head=head->next; delete t; } }
void List::push_front(const string& v) {
    LNode* n = new LNode(v);
    n->next = head;
    if(head) head->prev = n;
    head = n;
    if (!tail) tail = n;
}
void List::push_back(const string& v) {
    LNode* n = new LNode(v);
    n->prev = tail;
    if(tail) tail->next = n;
    tail = n;
    if (!head) head = n;
}
void List::pop_front() {
    if (!head) return;
    LNode* t = head;
    head = head->next;
    if (head) head->prev = nullptr;
    else tail = nullptr;
    delete t;
}
void List::pop_back() {
    if (!tail) return;
    LNode* t = tail;
    tail = tail->prev;
    if (tail) tail->next = nullptr;
    else head = nullptr;
    delete t;
}
void List::remove_by_value(const string& v) {
    LNode* cur = head;
    while(cur) {
        if(cur->val == v) {
            if(cur->prev) cur->prev->next = cur->next;
            else head = cur->next;
            if(cur->next) cur->next->prev = cur->prev;
            else tail = cur->prev;
            LNode* t = cur;
            cur = cur->next;
            delete t;
        } else cur=cur->next;
    }
}
LNode* List::find(const string& v) {
    LNode* cur = head;
    while(cur) {
        if(cur->val == v) return cur;
        cur = cur->next;
    }
    return nullptr;
}
void List::insert_after(const string& after, const string& val) {
    LNode* cur = head;
    while(cur) {
        if(cur->val == after) {
            LNode* n = new LNode(val);
            n->prev = cur;
            n->next = cur->next;
            if(cur->next) cur->next->prev = n;
            cur->next = n;
            if(cur == tail) tail = n;
            return;
        }
        cur = cur->next;
    }
}
void List::insert_before(const string& before, const string& val) {
    LNode* cur = head;
    while(cur) {
        if(cur->val == before) {
            LNode* n = new LNode(val);
            n->next = cur;
            n->prev = cur->prev;
            if(cur->prev) cur->prev->next = n;
            cur->prev = n;
            if(cur == head) head = n;
            return;
        }
        cur = cur->next;
    }
}
void List::remove_after(const string& after) {
    LNode* cur = head;
    while(cur && cur->next) {
        if(cur->val == after) {
            LNode* t = cur->next;
            cur->next = t->next;
            if(t->next) t->next->prev = cur;
            if(t == tail) tail = cur;
            delete t;
            return;
        }
        cur = cur->next;
    }
}
void List::remove_before(const string& before) {
    LNode* cur = head;
    while(cur) {
        if(cur->val == before && cur->prev) {
            LNode* t = cur->prev;
            cur->prev = t->prev;
            if(t->prev) t->prev->next = cur;
            if(t == head) head = cur;
            delete t;
            return;
        }
        cur = cur->next;
    }
}
void List::print() const {
    LNode* cur = head;
    cout << "[";
    while(cur) {
        cout << cur->val;
        if(cur->next) cout << "<->";
        cur = cur->next;
    }
    cout << "]\n";
}
string List::serialize() const {
    ostringstream oss;
    LNode* cur = head;
    while(cur) {
        oss << cur->val << "\n";
        cur = cur->next;
    }
    return oss.str();
}
void List::deserialize(const string& s) {
    while(head) { LNode* t=head; head=head->next; delete t; }
    head = tail = nullptr;
    istringstream iss(s);
    string line;
    while(getline(iss, line)) if (!line.empty()) push_back(line);
}
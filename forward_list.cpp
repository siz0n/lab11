#include "forward_list.h"
#include <iostream>
#include <sstream>

using namespace std;

ForwardList::ForwardList() : head(nullptr) {}
ForwardList::~ForwardList() { 
    while(head) 
    { 
        FNode* t=head; 
        head=head->next; 
        delete t; } 
    }
void ForwardList::push_front(const string& v) {
    FNode* n = new FNode(v); 
    n->next = head;
    head = n;
}
void ForwardList::push_back(const string& v) {
    FNode* n = new FNode(v);
    if (!head) { 
        head = n; 
        return;
    }
    FNode* cur=head; 
    while(cur->next) cur = cur->next;
    cur->next = n;
}
void ForwardList::pop_front() {
    if (!head) return;
    FNode* t = head; head = head->next; delete t;
}
void ForwardList::pop_back() {
    if (!head) return;
    if (!head->next) {
        delete head;
        head = nullptr;
        return;
    }
    FNode* cur = head;
    while (cur->next && cur->next->next) {
        cur = cur->next;
    }
    delete cur->next;
    cur->next = nullptr;
}
void ForwardList::remove_by_value(const string& v) {
    while (head && head->val == v) pop_front();
    FNode* cur = head;
    while(cur && cur->next) {
        if(cur->next->val == v) {
            FNode* t = cur->next;
            cur->next = t->next;
            delete t;
        } else cur=cur->next;
    }
}
FNode* ForwardList::find(const string& v) {
    FNode* cur = head;
    while (cur) {
        if (cur->val == v) return cur;
        cur = cur->next;
    }
    return nullptr;
}
void ForwardList::insert_after(const string& after, const string& val) {
    FNode* cur = head;
    while(cur) {
        if(cur->val == after) {
            FNode* n = new FNode(val);
            n->next = cur->next;
            cur->next = n;
            return;
        }
        cur = cur->next;
    }
}
void ForwardList::insert_before(const string& before, const string& val) {
    if(!head) return;
    if(head->val == before) { push_front(val); return; }
    FNode* prev = head;
    FNode* cur = head->next;
    while(cur) {
        if(cur->val == before) {
            FNode* n = new FNode(val);
            prev->next = n;
            n->next = cur;
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}
void ForwardList::remove_after(const string& after) {
    FNode* cur = head;
    while(cur && cur->next) {
        if(cur->val == after) {
            FNode* t = cur->next;
            cur->next = t->next;
            delete t;
            return;
        }
        cur = cur->next;
    }
}
void ForwardList::remove_before(const string& before) {
    if(!head || head->next == nullptr) return;
    if(head->next->val == before) { pop_front(); return; }
    FNode* prevprev = head;
    FNode* prev = head->next;
    FNode* cur = prev->next;
    while(cur) {
        if(cur->val == before) {
            FNode* t = prev;
            prevprev->next = cur;
            delete t;
            return;
        }
        prevprev = prev;
        prev = cur;
        cur = cur->next;
    }
}
void ForwardList::print() const {
    FNode* cur = head;
    cout << "[";
    while(cur) {
        cout << cur->val;
        if(cur->next) cout << "->";
        cur = cur->next;
    }
    cout << "]\n";
}
string ForwardList::serialize() const {
    ostringstream oss;
    FNode* cur = head;
    while(cur) {
        oss << cur->val << "\n";
        cur = cur->next;
    }
    return oss.str();
}
void ForwardList::deserialize(const string& s) {
    while(head) { FNode* t=head; head=head->next; delete t; }
    istringstream iss(s);
    string line;
    while(getline(iss, line)) if (!line.empty()) push_back(line);
}
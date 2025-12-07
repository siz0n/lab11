#include "queue.h"
#include <iostream>
#include <sstream>
#include <stdexcept>

using namespace std;

Queue::Queue() : front(nullptr), back(nullptr) {}
Queue::~Queue() { while(front) { QueueNode* t=front; front=front->next; delete t; } }
void Queue::push(const string& v) {
    QueueNode* n = new QueueNode(v);
    if (back) back->next = n;
    else front = n;
    back = n;
}
string Queue::pop() {
    if (!front) throw out_of_range("pop");
    string v = front->val;
    QueueNode* t = front;
    front = front->next;
    if (!front) back = nullptr;
    delete t;
    return v;
}
void Queue::print() const {
    QueueNode* cur = front;
    cout << "[";
    while(cur) {
        cout << cur->val;
        if(cur->next) cout << ", ";
        cur = cur->next;
    }
    cout << "]\n";
}
string Queue::serialize() const {
    ostringstream oss;
    QueueNode* cur = front;
    while(cur) {
        oss << cur->val << "\n";
        cur = cur->next;
    }
    return oss.str();
}
void Queue::deserialize(const string& s) {
    while(front) { QueueNode* t=front; front=front->next; delete t; }
    front = back = nullptr;
    istringstream iss(s);
    string line;
    while(getline(iss, line)) if (!line.empty()) push(line);
}
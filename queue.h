#pragma once
#include <string>
struct QueueNode {
    std::string val;
    QueueNode* next;
    QueueNode(const std::string& v) : val(v), next(nullptr) {}
};
struct Queue {
    QueueNode* front;
    QueueNode* back;
    Queue();
    ~Queue();
    void push(const std::string& v);
    std::string pop();
    void print() const;
    std::string serialize() const;
    void deserialize(const std::string& s);
};
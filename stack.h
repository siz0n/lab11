#pragma once
#include <string>
struct StackNode {
    std::string val;
    StackNode* next;
    StackNode(const std::string& v) : val(v), next(nullptr) {}
};
struct Stack {
    StackNode* top;
    Stack();
    ~Stack();
    void push(const std::string& v);
    std::string pop();
    void print() const;
    std::string serialize() const;
    void deserialize(const std::string& s);
};
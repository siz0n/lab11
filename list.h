#pragma once
#include <string>
struct LNode {
    std::string val;
    LNode* next;
    LNode* prev;
    LNode(const std::string& v) : val(v), next(nullptr), prev(nullptr) {}
};
struct List {
    LNode* head;
    LNode* tail;
    List();
    ~List();
    void push_front(const std::string& v);
    void push_back(const std::string& v);
    void pop_front();
    void pop_back();
    void remove_by_value(const std::string& v);
    LNode* find(const std::string& v);
    void insert_after(const std::string& after, const std::string& val);
    void insert_before(const std::string& before, const std::string& val);
    void remove_after(const std::string& after);
    void remove_before(const std::string& before);
    void print() const;
    std::string serialize() const;
    void deserialize(const std::string& s);
};
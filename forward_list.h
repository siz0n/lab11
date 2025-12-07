#pragma once
#include <string>
struct FNode {
    std::string val;
    FNode* next;
    FNode(const std::string& v) : val(v), next(nullptr) {}
};
struct ForwardList {
    FNode* head;
    ForwardList();
    ~ForwardList();
    void push_front(const std::string& v);
    void push_back(const std::string& v);
    void pop_front();
    void pop_back();
    void remove_by_value(const std::string& v);
    FNode* find(const std::string& v);
    void print() const;
    void insert_after(const std::string& after, const std::string& val);
    void insert_before(const std::string& before, const std::string& val);
    void remove_after(const std::string& after);
    void remove_before(const std::string& before);
    std::string serialize() const;
    void deserialize(const std::string& s);
};
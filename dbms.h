#pragma once
#include <string>
#include "array.h"
#include "forward_list.h"
#include "list.h"
#include "stack.h"
#include "queue.h"
#include "avltree.h"

enum class DSKind { ARRAY, FLIST, LLIST, STACK, QUEUE, AVL };

struct DSRecord {
    std::string name;
    DSKind kind;
    void* ptr;
};

class DBMS {
    DSRecord recs[64];
    int count; // сколько структур сейчас создано
public:
    DBMS();
    ~DBMS();
    void load(const std::string& filename);
    void save(const std::string& filename);
    void execute(const std::string& query);
    void clear();
private:
    int find(const std::string& name);
    DSRecord* add(const std::string& name, DSKind kind);
};
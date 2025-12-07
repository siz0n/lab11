#include "dbms.h"
#include "array.h"
#include "forward_list.h"
#include "list.h"
#include "stack.h"
#include "queue.h"
#include "avltree.h"
#include <iostream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <fstream>

using namespace std;

DBMS::DBMS() : count(0) {}
DBMS::~DBMS() { clear(); }

void DBMS::clear() {
    for (int i = 0; i < count; ++i) {
        switch (recs[i].kind) {
        case DSKind::ARRAY:   delete static_cast<MyArray*>(recs[i].ptr); break;
        case DSKind::FLIST:   delete static_cast<ForwardList*>(recs[i].ptr); break;
        case DSKind::LLIST:   delete static_cast<List*>(recs[i].ptr); break;
        case DSKind::STACK:   delete static_cast<Stack*>(recs[i].ptr); break;
        case DSKind::QUEUE:   delete static_cast<Queue*>(recs[i].ptr); break;
        case DSKind::AVL:     delete static_cast<AVLTree*>(recs[i].ptr); break;
        }
    }
    count = 0;
}

int DBMS::find(const std::string& name) {
    for (int i = 0; i < count; ++i)
        if (recs[i].name == name)
            return i;
    return -1;
}

DSRecord* DBMS::add(const std::string& name, DSKind kind) {
    recs[count].name = name;
    recs[count].kind = kind;
    switch (kind) {
        case DSKind::ARRAY: recs[count].ptr = new MyArray(); break;
        case DSKind::FLIST: recs[count].ptr = new ForwardList(); break;
        case DSKind::LLIST: recs[count].ptr = new List(); break;
        case DSKind::STACK: recs[count].ptr = new Stack(); break;
        case DSKind::QUEUE: recs[count].ptr = new Queue(); break;
        case DSKind::AVL:   recs[count].ptr = new AVLTree(); break;
    }
    ++count;
    return &recs[count-1];
}

void DBMS::load(const std::string& filename) {
    clear();
    ifstream fin(filename);
    if (!fin) return;
    string line, type, name, content;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        istringstream iss(line);
        iss >> type >> name;
        content.clear();
        while (getline(fin, line) && line != "END$") {
            content += line + "\n";
        }
        if (type == "ARRAY") {
            auto* arr = new MyArray();
            arr->deserialize(content);
            recs[count++] = DSRecord{name, DSKind::ARRAY, arr};
        } else if (type == "FLIST") {
            auto* fl = new ForwardList();
            fl->deserialize(content);
            recs[count++] = DSRecord{name, DSKind::FLIST, fl};
        } else if (type == "LLIST") {
            auto* ll = new List();
            ll->deserialize(content);
            recs[count++] = DSRecord{name, DSKind::LLIST, ll};
        } else if (type == "STACK") {
            auto* st = new Stack();
            st->deserialize(content);
            recs[count++] = DSRecord{name, DSKind::STACK, st};
        } else if (type == "QUEUE") {
            auto* q = new Queue();
            q->deserialize(content);
            recs[count++] = DSRecord{name, DSKind::QUEUE, q};
        } else if (type == "AVL") {
            auto* avl = new AVLTree();
            avl->deserialize(content);
            recs[count++] = DSRecord{name, DSKind::AVL, avl};
        }
    }
}

void DBMS::save(const std::string& filename) {
    ofstream fout(filename);
    for (int i = 0; i < count; ++i) {
        string type, data;
        switch (recs[i].kind) {
            case DSKind::ARRAY:
                type = "ARRAY";
                data = static_cast<MyArray*>(recs[i].ptr)->serialize();
                break;
            case DSKind::FLIST:
                type = "FLIST";
                data = static_cast<ForwardList*>(recs[i].ptr)->serialize();
                break;
            case DSKind::LLIST:
                type = "LLIST";
                data = static_cast<List*>(recs[i].ptr)->serialize();
                break;
            case DSKind::STACK:
                type = "STACK";
                data = static_cast<Stack*>(recs[i].ptr)->serialize();
                break;
            case DSKind::QUEUE:
                type = "QUEUE";
                data = static_cast<Queue*>(recs[i].ptr)->serialize();
                break;
            case DSKind::AVL:
                type = "AVL";
                data = static_cast<AVLTree*>(recs[i].ptr)->serialize();
                break;
        }
        fout << type << " " << recs[i].name << "\n";
        fout << data;
        fout << "END$\n";
    }
}

static vector<string> split(const string& s, char delim = ' ') {
    vector<string> tokens;
    istringstream iss(s);
    string token;
    while (getline(iss, token, delim)) {
        if (!token.empty())
            tokens.push_back(token);
    }
    return tokens;
}

void DBMS::execute(const std::string& query) {
    auto tokens = split(query, ' ');
    if (tokens.empty()) return;
    string cmd = tokens[0];

    // МАССИВ
    if (cmd == "MPUSH") {
        if (tokens.size() < 3) return;
        int idx = find(tokens[1]);
        MyArray* arr;
        if (idx == -1) arr = static_cast<MyArray*>(add(tokens[1], DSKind::ARRAY)->ptr);
        else arr = static_cast<MyArray*>(recs[idx].ptr);
        arr->push_back(tokens[2]);
    } else if (cmd == "MINSERT") {
        if (tokens.size() < 4) return;
        int idx = find(tokens[1]);
        if (idx == -1) return;
        MyArray* arr = static_cast<MyArray*>(recs[idx].ptr);
        int pos = stoi(tokens[2]);
        arr->insert(pos, tokens[3]);
    } else if (cmd == "MDEL") {
        if (tokens.size() < 3) return;
        int idx = find(tokens[1]);
        if (idx == -1) return;
        MyArray* arr = static_cast<MyArray*>(recs[idx].ptr);
        int pos = stoi(tokens[2]);
        arr->remove(pos);
    } else if (cmd == "MSET") {
        if (tokens.size() < 4) return;
        int idx = find(tokens[1]);
        if (idx == -1) return;
        MyArray* arr = static_cast<MyArray*>(recs[idx].ptr);
        int pos = stoi(tokens[2]);
        arr->set(pos, tokens[3]);
    } else if (cmd == "MGET") {
        if (tokens.size() < 3) return;
        int idx = find(tokens[1]);
        if (idx == -1) return;
        MyArray* arr = static_cast<MyArray*>(recs[idx].ptr);
        int pos = stoi(tokens[2]);
        string v;
        try {
            v = arr->at(pos);
        } catch (...) {
            v = "<ERR>";
        }
        cout << v << endl;
    } else if (cmd == "MPRINT") {
        if (tokens.size() < 2) return;
        int idx = find(tokens[1]);
        if (idx == -1) return;
        MyArray* arr = static_cast<MyArray*>(recs[idx].ptr);
        arr->print();
    }

    // ОДНОСВЯЗНЫЙ СПИСОК
    else if (cmd == "FPUSH") {
        if (tokens.size() < 4) return;
        int idx = find(tokens[1]);
        ForwardList* fl;
        if (idx == -1) fl = static_cast<ForwardList*>(add(tokens[1], DSKind::FLIST)->ptr);
        else fl = static_cast<ForwardList*>(recs[idx].ptr);
        if (tokens[2] == "HEAD") fl->push_front(tokens[3]);
        else if (tokens[2] == "TAIL") fl->push_back(tokens[3]);
    } else if (cmd == "FDEL") {
        if (tokens.size() < 3) return;
        int idx = find(tokens[1]);
        if (idx == -1) return;
        ForwardList* fl = static_cast<ForwardList*>(recs[idx].ptr);
        if (tokens[2] == "HEAD") fl->pop_front();
        else if (tokens[2] == "VAL" && tokens.size() > 3) fl->remove_by_value(tokens[3]);
    } else if (cmd == "FGET") {
        if (tokens.size() < 4) return;
        int idx = find(tokens[1]);
        if (idx == -1) return;
        ForwardList* fl = static_cast<ForwardList*>(recs[idx].ptr);
        if (tokens[2] == "VAL") cout << (fl->find(tokens[3]) ? "TRUE" : "FALSE") << endl;
    } else if(cmd == "FPUSH_AFTER" && tokens.size() >= 4) {
        int idx = find(tokens[1]);
        if(idx == -1) return;
        ForwardList* fl = static_cast<ForwardList*>(recs[idx].ptr);
        fl->insert_after(tokens[2], tokens[3]);
    } else if(cmd == "FPUSH_BEFORE" && tokens.size() >= 4) {
        int idx = find(tokens[1]);
        if(idx == -1) return;
        ForwardList* fl = static_cast<ForwardList*>(recs[idx].ptr);
        fl->insert_before(tokens[2], tokens[3]);
    } else if(cmd == "FDEL_AFTER" && tokens.size() >= 3) {
        int idx = find(tokens[1]);
        if(idx == -1) return;
        ForwardList* fl = static_cast<ForwardList*>(recs[idx].ptr);
        fl->remove_after(tokens[2]);
    } else if(cmd == "FDEL_BEFORE" && tokens.size() >= 3) {
        int idx = find(tokens[1]);
        if(idx == -1) return;
        ForwardList* fl = static_cast<ForwardList*>(recs[idx].ptr);
        fl->remove_before(tokens[2]);
    } else if(cmd == "FDEL_TAIL" && tokens.size() >= 2) { // Новый код для pop_back
        int idx = find(tokens[1]);
        if(idx == -1) return;
        ForwardList* fl = static_cast<ForwardList*>(recs[idx].ptr);
        fl->pop_back();
    }

    // ДВУСВЯЗНЫЙ СПИСОК
    else if (cmd == "LPUSH") {
        if (tokens.size() < 4) return;
        int idx = find(tokens[1]);
        List* l;
        if (idx == -1) l = static_cast<List*>(add(tokens[1], DSKind::LLIST)->ptr);
        else l = static_cast<List*>(recs[idx].ptr);
        if (tokens[2] == "HEAD") l->push_front(tokens[3]);
        else if (tokens[2] == "TAIL") l->push_back(tokens[3]);
    } else if (cmd == "LDEL") {
        if (tokens.size() < 3) return;
        int idx = find(tokens[1]);
        if (idx == -1) return;
        List* l = static_cast<List*>(recs[idx].ptr);
        if (tokens[2] == "HEAD") l->pop_front();
        else if (tokens[2] == "TAIL") l->pop_back();
        else if (tokens[2] == "VAL" && tokens.size()>3) l->remove_by_value(tokens[3]);
    } else if (cmd == "LGET") {
        if (tokens.size() < 4) return;
        int idx = find(tokens[1]);
        if (idx == -1) return;
        List* l = static_cast<List*>(recs[idx].ptr);
        if (tokens[2] == "VAL") cout << (l->find(tokens[3]) ? "TRUE" : "FALSE") << endl;
    } else if(cmd == "LPUSH_AFTER" && tokens.size() >= 4) {
        int idx = find(tokens[1]);
        if(idx == -1) return;
        List* l = static_cast<List*>(recs[idx].ptr);
        l->insert_after(tokens[2], tokens[3]);
    } else if(cmd == "LPUSH_BEFORE" && tokens.size() >= 4) {
        int idx = find(tokens[1]);
        if(idx == -1) return;
        List* l = static_cast<List*>(recs[idx].ptr);
        l->insert_before(tokens[2], tokens[3]);
    } else if(cmd == "LDEL_AFTER" && tokens.size() >= 3) {
        int idx = find(tokens[1]);
        if(idx == -1) return;
        List* l = static_cast<List*>(recs[idx].ptr);
        l->remove_after(tokens[2]);
    } else if(cmd == "LDEL_BEFORE" && tokens.size() >= 3) {
        int idx = find(tokens[1]);
        if(idx == -1) return;
        List* l = static_cast<List*>(recs[idx].ptr);
        l->remove_before(tokens[2]);
    }

    // СТЕК
    else if (cmd == "SPUSH") {
        if (tokens.size() < 3) return;
        int idx = find(tokens[1]);
        Stack* s;
        if (idx == -1) s = static_cast<Stack*>(add(tokens[1], DSKind::STACK)->ptr);
        else s = static_cast<Stack*>(recs[idx].ptr);
        s->push(tokens[2]);
    } else if (cmd == "SPOP") {
        if (tokens.size() < 2) return;
        int idx = find(tokens[1]);
        if (idx == -1) return;
        Stack* s = static_cast<Stack*>(recs[idx].ptr);
        s->pop();
    } else if (cmd == "SPRINT") {
        if (tokens.size() < 2) return;
        int idx = find(tokens[1]);
        if (idx == -1) return;
        Stack* s = static_cast<Stack*>(recs[idx].ptr);
        s->print();
    }

    // ОЧЕРЕДЬ
    else if (cmd == "QPUSH") {
        if (tokens.size() < 3) return;
        int idx = find(tokens[1]);
        Queue* q;
        if (idx == -1) q = static_cast<Queue*>(add(tokens[1], DSKind::QUEUE)->ptr);
        else q = static_cast<Queue*>(recs[idx].ptr);
        q->push(tokens[2]);
    } else if (cmd == "QPOP") {
        if (tokens.size() < 2) return;
        int idx = find(tokens[1]);
        if (idx == -1) return;
        Queue* q = static_cast<Queue*>(recs[idx].ptr);
        q->pop();
    } else if (cmd == "QPRINT") {
        if (tokens.size() < 2) return;
        int idx = find(tokens[1]);
        if (idx == -1) return;
        Queue* q = static_cast<Queue*>(recs[idx].ptr);
        q->print();
    }

    // AVL-ДЕРЕВО
    else if (cmd == "TINSERT") {
        if (tokens.size() < 3) return;
        int idx = find(tokens[1]);
        AVLTree* t;
        if (idx == -1) t = static_cast<AVLTree*>(add(tokens[1], DSKind::AVL)->ptr);
        else t = static_cast<AVLTree*>(recs[idx].ptr);
        t->insert(tokens[2]);
    } else if (cmd == "TDEL") {
        if (tokens.size() < 3) return;
        int idx = find(tokens[1]);
        if (idx == -1) return;
        AVLTree* t = static_cast<AVLTree*>(recs[idx].ptr);
        t->remove(tokens[2]);
    } else if (cmd == "TGET") {
        if (tokens.size() < 3) return;
        int idx = find(tokens[1]);
        if (idx == -1) return;
        AVLTree* t = static_cast<AVLTree*>(recs[idx].ptr);
        cout << (t->find(tokens[2]) ? "TRUE" : "FALSE") << endl;
    } else if (cmd == "TPRINT") {
        if (tokens.size() < 2) return;
        int idx = find(tokens[1]);
        if (idx == -1) return;
        AVLTree* t = static_cast<AVLTree*>(recs[idx].ptr);
        t->print();
    }

    // HELP
    else if (cmd == "HELP") {
        cout <<
            "МАССИВ (M): MPUSH name val | MINSERT name pos val | MDEL name pos | MSET name pos val | MGET name pos | MPRINT name\n"
            "ОДНОСВЯЗНЫЙ СПИСОК (F): FPUSH name HEAD/TAIL val | FDEL name HEAD | FDEL name VAL val | FGET name VAL val | FPUSH_AFTER name after val | FPUSH_BEFORE name before val | FDEL_AFTER name after | FDEL_BEFORE name before | FDEL_TAIL name — удалить последний элемент | FPRINT name\n"
            "ДВУСВЯЗНЫЙ СПИСОК (L): LPUSH name HEAD/TAIL val | LDEL name HEAD/TAIL/VAL val | LGET name VAL val | LPUSH_AFTER name after val | LPUSH_BEFORE name before val | LDEL_AFTER name after | LDEL_BEFORE name before | LPRINT name\n"
            "СТЕК (S): SPUSH name val | SPOP name | SPRINT name\n"
            "ОЧЕРЕДЬ (Q): QPUSH name val | QPOP name | QPRINT name\n"
            "ДЕРЕВО (T): TINSERT name val | TDEL name val | TGET name val | TPRINT name\n"
            "HELP — справка\n";
    }

    // ПЕЧАТЬ
    else if (cmd == "PRINT") {
        if (tokens.size() < 2) return;
        int idx = find(tokens[1]);
        if (idx == -1) return;
        switch (recs[idx].kind) {
            case DSKind::ARRAY: static_cast<MyArray*>(recs[idx].ptr)->print(); break;
            case DSKind::FLIST: static_cast<ForwardList*>(recs[idx].ptr)->print(); break;
            case DSKind::LLIST: static_cast<List*>(recs[idx].ptr)->print(); break;
            case DSKind::STACK: static_cast<Stack*>(recs[idx].ptr)->print(); break;
            case DSKind::QUEUE: static_cast<Queue*>(recs[idx].ptr)->print(); break;
            case DSKind::AVL:   static_cast<AVLTree*>(recs[idx].ptr)->print(); break;
        }
    }
}
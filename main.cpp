#include "dbms.h"
#include <iostream>
#include <string>
#include <fstream>

int main(int argc, char* argv[]) {
    std::string filename, query, script;
    bool in_memory = false;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--file" && i+1 < argc) filename = argv[++i];
        else if (arg == "--query" && i+1 < argc) query = argv[++i];
        else if (arg == "--memory") in_memory = true;
        else if (arg == "--script" && i+1 < argc) script = argv[++i];
    }

    DBMS dbms;
    if (!in_memory && !filename.empty()) dbms.load(filename);


    if (!script.empty()) {
        std::ifstream fin(script);
        std::string line;
        while (std::getline(fin, line)) {
            if (line.empty()) continue;
            dbms.execute(line);
        }
    }

    else if (!query.empty()) {
        dbms.execute(query);
    }
  
    else {
        std::string line;
        std::cout << "Введите команды (конец — пустая строка):\n";
        while (true) {
            std::getline(std::cin, line);
            if (line.empty()) break;
            dbms.execute(line);
        }
    }

    if (!in_memory && !filename.empty()) dbms.save(filename);
    return 0;
}
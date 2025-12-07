#include "utils.h"
#include <sstream>

using namespace std;

vector<string> split(const string& s, char delim) {
    vector<string> out; istringstream iss(s); string item;
    while(getline(iss, item, delim)) if (!item.empty()) out.push_back(item);
    return out;
}
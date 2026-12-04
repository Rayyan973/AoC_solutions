#include <iostream>
#include <fstream>
#include <sstream>

#include "functions.h"
using namespace std;

vector<vector<char>> read(const string& filename) {
    ifstream file(filename);
    if(!file.is_open()) { cout<<"error opening file.\n"; return {}; }
    
    string line;
    vector<vector<char>> ans;
    
    while(getline(file, line)) {
        if(!line.empty() && line.back() == '\r') line.pop_back();
        if(!line.empty()) ans.emplace_back(line.begin(), line.end());
    }

    file.close();
    return ans;
}
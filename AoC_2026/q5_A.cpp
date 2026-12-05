#include <iostream>
#include "functions.h"
#include <vector>
#include <string>
#include <algorithm>
#include <sstream>
#include <set>
using namespace std;

enum class OpType { APPEND, MUL, DIV, REPLACE, OCT, BKSP };
//oct = OCT, bksp = BKSP, 

struct Button {
    OpType type;
    long long arg1 = 0;
    string target = "";
    string replacement = "";
};

Button parseButton(const string& token) {
    string inner = token.substr(1, token.size()-2); //remove the [ and ]
    
    Button btn;

    if(inner == "oct") btn.type = OpType::OCT;
    else if(inner == "bksp") btn.type = OpType::BKSP;
    else if(inner[0] == '*') {
        btn.type = OpType::MUL;
        btn.arg1 = stoll(inner.substr(1));
    }
    else if(inner[0] == '/') {
        btn.type = OpType::DIV;
        btn.arg1 = stoll(inner.substr(1));
    }
    else if(inner.find("->") != string::npos) {
        btn.type = OpType::REPLACE;
        int arrowIdx = inner.find("->");
        btn.target = inner.substr(0, arrowIdx);
        btn.replacement = inner.substr(arrowIdx + 2);
    }
    else { 
        // case [A]
        btn.type = OpType::APPEND;
        btn.target = inner;
    }

    return btn;
}

string replaceAll(string str, const string& from, const string& to) {
    if (from.empty()) return str;

    size_t pos = 0;
    while ((pos = str.find(from, pos)) != string::npos) {
        str.replace(pos, from.size(), to);
        pos += to.size();
    }

    return str;
}

long long applyButton(long long val, const Button& btn) {
    switch(btn.type) {
        case OpType::APPEND: {
            if(val==0) return stoll(btn.target);
            return stoll(to_string(val) + btn.target);
        }
        case OpType::MUL: {
            return val * btn.arg1;
        }
        case OpType::DIV: {
            return val / btn.arg1;
        }
        case OpType::REPLACE: {
            string s = to_string(val);
            s = replaceAll(s, btn.target, btn.replacement);
            return s.empty() ? 0 : stoll(s);
        }
        case OpType::OCT: {
            if(val==0) return 0;
            string octal = "";
            long long temp = val;
            while(temp>0) {
                octal += to_string(temp%8);
                temp /= 8;
            }
            std::reverse(octal.begin(), octal.end());
            return stoll(octal);
        }
        case OpType::BKSP: {
            return val/10;
        }
    }

    return val;
}



int main() {
    vector<vector<char>> data = read("input_AoC_26_q5.txt");
    int n = data[0].size();
    
    vector<char> line = data[0];
    string input(line.begin(), line.end());
    istringstream stream(input);

    vector<Button> buttons;
    string token;

    while(stream >> token) {
        if(!token.empty() && token.front() == '[' && token.back() == ']') {
            buttons.push_back(parseButton(token));
        }
    }

    set<long long> reachable = {0};
    set<long long> front = {0};

    for(int press = 1; press<=3; press++) {
        set<long long> next;
        for(long long val : front) {
            for(const auto& btn : buttons) {
                long long next_val = applyButton(val, btn);
                reachable.insert(next_val);
                next.insert(next_val);
            }
        }

        front = move(next);
    }

    long long total_sum = 0;
    for(long long num : reachable) total_sum += num;

    cout<<total_sum<<endl;


    return 0;
}
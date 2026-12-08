#include <iostream>
#include "functions.h"
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <utility>
using namespace std;

using Point = pair<long long, long long>;
enum class RuleType { AT, FROM, BETWEEN };

struct Rule {
    RuleType type;
    long long dx=0, dy=0;
    string ref1, ref2;
};

unordered_map<string, Rule> rules;
unordered_map<string, Point> memo;

Point parseCoordinates(const string& s) {
    size_t comma = s.find(',');
    long long x = stoll(s.substr(0, comma));
    long long y = stoll(s.substr(comma+1));

    return {x, y};
}

void parseLine(const string& line) {
    stringstream ss(line);
    string target, is_word, type_word;
    ss >> target >> is_word >> type_word;

    Rule r;

    if (type_word == "at") {
        std::string coord_str;
        ss >> coord_str;
        auto [x, y] = parseCoordinates(coord_str);
        r = {RuleType::AT, x, y, "", ""};
    } 
    else if (type_word == "between") {
        std::string and_word;
        r.type = RuleType::BETWEEN;
        ss >> r.ref1 >> and_word >> r.ref2;
    } 
    else { 
        std::string from_word;
        auto [dx, dy] = parseCoordinates(type_word);
        r.type = RuleType::FROM;
        r.dx = dx;
        r.dy = dy;
        ss >> from_word >> r.ref1;
    }

    rules[target] = r;
}

//recursive solving function
Point solve(const string& name) {
    if(memo.count(name)) return memo[name];

    const Rule& r = rules[name];
    Point result;

    if(r.type == RuleType::AT) {
        result = {r.dx, r.dy};
    }
    else if(r.type == RuleType::FROM) {
        Point base = solve(r.ref1);
        result = {base.first + r.dx, base.second + r.dy};
    }
    else if(r.type == RuleType::BETWEEN) {
        Point p1 = solve(r.ref1);
        Point p2 = solve(r.ref2);
        result = {(p1.first + p2.first) / 2, (p1.second + p2.second) / 2};
    }

    return memo[name] = result;
}

int main() {
    ifstream file("input_AoC_26_q7.txt");
    string line;
    while(getline(file, line)) {
        parseLine(line);
    }

    Point ans = solve("SHOVEL");
    cout<<ans.first<<", "<<ans.second<<endl;

    return 0;
}
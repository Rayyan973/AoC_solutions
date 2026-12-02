#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>

using namespace std;

unordered_map<char, int> mp = {{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};

int findDistance(string s, int startIdx) {
    long long total_steps=0;
    int idx = startIdx;

    int n = s.size();
    for(int i=0; i<n; i++) {
        char c = s[i];
        int step = mp[c];
        int dist = (step - idx + 6)%6;

        if(dist == 0) {
            total_steps += 6;
        }
        else total_steps += dist;
        idx = step;
    }

    return total_steps;
}

int main() {
    ifstream file("input_AoC_26_q2.txt");
    string s;
    getline(file, s);
    int n = s.size();

    unordered_map<char, int> freq_map;
    for(char c : s) freq_map[c]++;

    string rearranged = "";
    int r = freq_map['r'], o = freq_map['o'], y = freq_map['y'], g = freq_map['g'], b = freq_map['b'], v = freq_map['v'];
    for(int i=0; i<r; i++) rearranged += 'r';
    for(int i=0; i<v; i++) rearranged += 'v';
    for(int i=0; i<b; i++) rearranged += 'b';
    for(int i=0; i<g; i++) rearranged += 'g';
    for(int i=0; i<y; i++) rearranged += 'y';
    for(int i=0; i<o; i++) rearranged += 'o';
    
    long long steps = findDistance(rearranged, 0);
    
    cout<<steps<<endl;

    file.close();

    return 0;
}
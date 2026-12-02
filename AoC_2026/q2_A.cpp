#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>

using namespace std;

int main() {
    ifstream file("input_AoC_26_q2.txt");
    
    string line;
    unordered_map<char, int> mp = {{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};
    long long total_steps = 0;
    int idx = 0;
    
    while(getline(file, line)) {
        stringstream ss(line);
        // cout<<ss.str()<<endl;
        string s = ss.str();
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
    }

    cout<<total_steps<<endl;

    file.close();

    return 0;
}
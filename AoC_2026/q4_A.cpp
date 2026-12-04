#include "functions.h"
#include <iostream>
#include <vector>
#include <string>
using namespace std;





int main() {
    vector<vector<char>> data = read("input_AoC_26_q4.txt");


    int cost = 0;
    for(vector<char> row : data) {
        int n = row.size();
        string s(row.begin(), row.end());
        for(int len=1; len<=n; len++) {
            bool valid = true;
            vector<char> pattern(len, '?');

            for (int i = 0; i < n; i++) {
                if (row[i] == '?') continue;

                int mod = i % len;
                if (pattern[mod] == '?') {
                    pattern[mod] = row[i];
                } else if (pattern[mod] != row[i]) {
                    valid = false;
                    break;
                }
            }

            if (valid) {
                cost += len;
                break;
            }
        }
    }


    cout<<cost<<endl;

    return 0;
}
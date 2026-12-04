#include "functions.h"
#include <iostream>
#include <vector>
#include <string>
using namespace std;





int main() {
    vector<vector<char>> data = read("input_AoC_26_q4.txt");


    int cost = 0;
    vector<char> barcode;
    for(vector<char> bar : data) {
        for(char c : bar) {
            barcode.push_back(c);
        }
    }

    int n = barcode.size();

    for (int len = 1; len <= n; len++) {
        bool valid = true;
        vector<char> pattern(len, '?');

        for (int i = 0; i < n; i++) {
            if (barcode[i] == '?') continue;

            int mod = i % len;
            if (pattern[mod] == '?') {
                pattern[mod] = barcode[i];
            } else if (pattern[mod] != barcode[i]) {
                valid = false;
                break;
            }
        }

        if (valid) {
            cout<<len<<endl;
            break;
        }
    }

    return 0;
}
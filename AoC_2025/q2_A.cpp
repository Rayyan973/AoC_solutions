#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

int main() {
    ifstream file("input_AoC_25_q2.txt");

    string line;
    getline(file, line);
    stringstream ss(line);
    string token;

    long long total = 0;

    while (getline(ss, token, ',')) {
        int pos = token.find('-');
        long long low  = stoll(token.substr(0, pos));
        long long high = stoll(token.substr(pos + 1));

        for (long long n = low; n <= high; n++) {
            string s = to_string(n);
            if (s.size() % 2 != 0) continue;
            if (s.substr(0, s.size()/2) == s.substr(s.size()/2)) total += n;
        }
    }

    cout << total << endl;
    return 0;
}
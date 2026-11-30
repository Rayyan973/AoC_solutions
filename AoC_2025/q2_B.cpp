#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

bool invalid(const string& s) {
    int n = s.size();
    for(int k=1; k<=n/2; k++) {
        if(n%k != 0) continue;
        bool ok = true;
        for(int i=k; i<n; i++) {
            if(s[i] != s[i-k]) {
                ok = false;
                break;
            }
        }
        if(ok) return true;
    }
    return false;
}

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
            if(invalid(s)) total += n;
        }
    }

    cout << total << endl;
    return 0;
}
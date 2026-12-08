#include <iostream>
#include <string>
#include <stack>
using namespace std;

// Seed: vgbkdrqc
// Password start: 1279
// Password length: 16

int main() {
    string s = "vgbkdrqc";
    long long pswd_start = 100000000000000+1279, pswd_len = 16;
    long long length = pswd_len+pswd_start;
    
    long long N = 0;
    while(s.size() < length) {
        N++;
        long long idx = N-1;
        long long start = idx;
        stack<char> st;
        for(; idx<start+N; idx++) {
            st.push(s[idx]);
        }
        while(!st.empty()) {
            s.push_back(st.top());
            st.pop();
        }
    }

    string result = s.substr(pswd_start-1, pswd_len);
    cout<<result<<endl;
    cout<<result.size()<<endl;

    return 0;
}
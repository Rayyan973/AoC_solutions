#include <iostream>
#include <string>
#include <stack>
using namespace std;

// Seed: vgbkdrqc
// Password start: 1279
// Password length: 16

int main() {
    string s = "vgbkdrqc";
    int pswd_start = 1279, pswd_len = 16;
    int length = pswd_len+pswd_start;
    
    int N = 0;
    while(s.size() < length) {
        N++;
        int idx = N-1;
        int start = idx;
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
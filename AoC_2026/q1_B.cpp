#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <climits>

using namespace std;

int main() {
    ifstream file("input_AoC_26_q1.txt");
    
    string line;
    unordered_map<int, int> mp;
    
    while(getline(file, line)) {
        stringstream ss(line);
        // cout<<ss.str()<<endl;
        int num;
        if (ss >> num) {
            mp[num]++;
        }
    }

    int freq1=INT_MAX, freq2=INT_MAX, freq3=INT_MAX;
    long long num1=0, num2=0, num3=0;
    
    for(auto& [num, freq] : mp) {
        if (freq < freq1) {
            freq3 = freq2; num3 = num2;
            freq2 = freq1; num2 = num1;
            freq1 = freq;  num1 = num;
        } else if (freq < freq2) {
            freq3 = freq2; num3 = num2;
            freq2 = freq;  num2 = num;
        } else if (freq < freq3) {
            freq3 = freq;  num3 = num;
        }
    }




    cout<<num1*num2*num3<<endl;

    file.close();

    return 0;
}
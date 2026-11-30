#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

int main() {
    ifstream file("input_AoC_25_q1.txt");
    
    string line;
    int pos = 50;
    int count = 0;
    while(getline(file, line)) {
        stringstream ss(line);
        // cout<<ss.str()<<endl;
        string str = ss.str();
        int direction = (str[0] == 'L') ? -1 : 1;
        int step = stoi(str.substr(1));
        pos = (pos + direction*step) % 100;

        if (pos == 0) count++;
    }


    cout<<count<<endl;

    file.close();

    return 0;
}
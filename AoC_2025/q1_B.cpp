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
        
        if(direction == 1) {
            count += (pos + step)/100;
            pos = (pos + step)%100;
        }
        else if(direction == -1) {
            int distance_to_zero = (pos==0) ? 100 : pos;
            if(step >= distance_to_zero) {
                count += 1 + (step - distance_to_zero)/100;
            }
            pos = ((pos - step)%100 + 100) % 100;
        }
    }


    cout<<count<<endl;

    file.close();

    return 0;
}
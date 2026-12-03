#include "functions.h"
#include <iostream>
#include <vector>
using namespace std;

int numberOfSquares(vector<vector<char>>& data) {
    int count = 0;
    int rows = data.size();
    int cols = data[0].size();
    
    for(int r1=0; r1<rows; r1++) {
        for(int c1=0; c1 < cols; c1++) {
            if(data[r1][c1] != '#') continue;

            for(int c2=c1+1; c2 < cols; c2++) {
                if(data[r1][c2] != '#') continue;
                int r2 = r1 + (c2-c1);

                if(r2<rows && data[r2][c1]=='#' && data[r2][c2]=='#') count++;
            }
        }
    }

    return count;
}



int main() {
    vector<vector<char>> data = read("input_AoC_26_q3.txt");

    int count = numberOfSquares(data);
    cout<<count<<endl;

    return 0;
}
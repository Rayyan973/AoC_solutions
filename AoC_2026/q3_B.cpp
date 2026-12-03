#include "functions.h"
#include <iostream>
#include <vector>
using namespace std;

int numberOfSquaresWithDiagonals(vector<vector<char>>& data) {
    int count = 0;
    int rows = data.size();
    int cols = data[0].size();
    
    for(int r1=0; r1<rows; r1++) {
        for(int c1=0; c1 < cols; c1++) {
            if(data[r1][c1] != '#') continue;

            for(int dr=0; r1+dr < rows; dr++) {
                for(int dc=1; c1+dc < cols; dc++) {
                    int r2 = r1+dr; int c2 = c1+dc;
                    int r3 = r1+dc; int c3 = c1-dr;
                    int r4 = r1+dr+dc; int c4 = c1+dc-dr;

                    if(r4>=rows || c3<0 || c4<0 || c4>=cols) continue;

                    if(data[r2][c2]=='#' && data[r3][c3]=='#' && data[r4][c4]=='#') count++;
                }
            }
        }
    }

    return count;
}



int main() {
    vector<vector<char>> data = read("input_AoC_26_q3.txt");

    int count = numberOfSquaresWithDiagonals(data);
    cout<<count<<endl;

    return 0;
}
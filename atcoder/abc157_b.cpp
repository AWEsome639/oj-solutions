#include <bits/stdc++.h>
using namespace std;

int main() {
    int A[3][3];
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            cin >> A[i][j];
        }
    }
    int N;
    cin >> N;
    vector<int> b(N);
    for (int i = 0; i < N; ++i) {
        cin >> b[i];
    }
    bool marked[3][3] = {};
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            for (int k = 0; k < N; ++k) {
                if (A[i][j] == b[k]) {
                    marked[i][j] = true;
                }
            }
        }
    }
    bool bingo = false;
    // rows
    for (int i = 0; i < 3; ++i) {
        if (marked[i][0] && marked[i][1] && marked[i][2]) bingo = true;
    }
    // columns
    for (int j = 0; j < 3; ++j) {
        if (marked[0][j] && marked[1][j] && marked[2][j]) bingo = true;
    }
    // diagonals
    if (marked[0][0] && marked[1][1] && marked[2][2]) bingo = true;
    if (marked[0][2] && marked[1][1] && marked[2][0]) bingo = true;
    cout << (bingo ? "Yes" : "No") << endl;
    return 0;
}

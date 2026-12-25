#include <bits/stdc++.h>
// ASCII only comments
using namespace std;

int main() {
    int H, W;
    cin >> H >> W;
    vector<vector<int>> A(H, vector<int>(W));
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            cin >> A[i][j];
        }
    }
    for (int i = 0; i < H; ++i) {
        string s;
        for (int j = 0; j < W; ++j) {
            if (A[i][j] == 0) {
                s += '.';
            } else {
                s += char('A' + (A[i][j] - 1));
            }
        }
        cout << s << '\n';
    }
    return 0;
}

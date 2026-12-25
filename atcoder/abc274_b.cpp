#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int H, W;
    cin >> H >> W;
    vector<int> cnt(W, 0); // cnt[j]: number of '#' in column j (0-based)
    for (int i = 0; i < H; ++i) {
        string row;
        cin >> row;
        for (int j = 0; j < W; ++j) {
            if (row[j] == '#') {
                cnt[j]++;
            }
        }
    }
    for (int j = 0; j < W; ++j) {
        if (j > 0) cout << ' ';
        cout << cnt[j];
    }
    cout << endl;
    return 0;
}

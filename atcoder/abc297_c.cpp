#include <bits/stdc++.h>
// ASCII only comments

using namespace std;

int main() {
    int H, W;
    cin >> H >> W;
    vector<string> S(H);
    for (int i = 0; i < H; ++i) {
        cin >> S[i];
    }
    for (int i = 0; i < H; ++i) {
        int j = 0;
        while (j < W - 1) {
            // If two consecutive 'T's, perform the operation
            if (S[i][j] == 'T' && S[i][j+1] == 'T') {
                S[i][j] = 'P';
                S[i][j+1] = 'C';
                j += 2; // Skip next, as it is now 'C'
            } else {
                ++j;
            }
        }
    }
    for (int i = 0; i < H; ++i) {
        cout << S[i] << '\n';
    }
    return 0;
}

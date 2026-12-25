#include <bits/stdc++.h>
using namespace std;

// Check if grid a (after s vertical and t horizontal shifts) matches grid b
bool check(const vector<string>& a, const vector<string>& b, int s, int t, int H, int W) {
    for (int i = 0; i < H; ++i) {
        int ai = (i + s) % H;
        for (int j = 0; j < W; ++j) {
            int aj = (j + t) % W;
            if (a[ai][aj] != b[i][j]) return false;
        }
    }
    return true;
}

int main() {
    int H, W;
    cin >> H >> W;
    vector<string> A(H), B(H);
    for (int i = 0; i < H; ++i) cin >> A[i];
    for (int i = 0; i < H; ++i) cin >> B[i];

    for (int s = 0; s < H; ++s) {
        for (int t = 0; t < W; ++t) {
            if (check(A, B, s, t, H, W)) {
                cout << "Yes" << endl;
                return 0;
            }
        }
    }
    cout << "No" << endl;
    return 0;
}

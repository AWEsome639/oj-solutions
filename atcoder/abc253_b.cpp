#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int H, W;
    if (!(cin >> H >> W)) return 0;
    vector<string> S(H);
    for (int i = 0; i < H; ++i) cin >> S[i];
    int r1 = -1, c1 = -1, r2 = -1, c2 = -1;
    for (int i = 0; i < H; ++i)
        for (int j = 0; j < W; ++j)
            if (S[i][j] == 'o') {
                if (r1 == -1) { r1 = i; c1 = j; }
                else { r2 = i; c2 = j; }
            }
    cout << abs(r1 - r2) + abs(c1 - c2) << "\n";
    return 0;
}

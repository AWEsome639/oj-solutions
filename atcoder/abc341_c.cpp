#include <bits/stdc++.h>
using namespace std;
static const int MAXW = 512;

// ABC341 C: fixed walk T from some land start cell, every visited cell must be land.
// Since every move is a fixed translation, the map start -> end is a bijection on
// surviving walks, so the number of possible start cells equals the number of
// possible current (end) positions. Track the set of possible positions after each
// move as one bitset per row: shift horizontally/vertically then AND with land cells.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int H, W, N;
    if (!(cin >> H >> W >> N)) return 0;
    string T;
    cin >> T;
    vector<string> S(H);
    for (int i = 0; i < H; ++i) cin >> S[i];
    vector<bitset<MAXW>> land(H), cur(H), nxt(H);
    for (int i = 0; i < H; ++i)
        for (int j = 0; j < W; ++j)
            if (S[i][j] == '.') land[i].set(j);
    cur = land; // possible starting cells are exactly the land cells
    for (int k = 0; k < N; ++k) {
        char c = T[k];
        for (int i = 0; i < H; ++i) {
            if (c == 'L') {
                nxt[i] = (cur[i] >> 1) & land[i];
            } else if (c == 'R') {
                nxt[i] = (cur[i] << 1) & land[i];
            } else if (c == 'U') {
                nxt[i] = (i + 1 < H) ? (cur[i + 1] & land[i]) : bitset<MAXW>();
            } else { // 'D'
                nxt[i] = (i - 1 >= 0) ? (cur[i - 1] & land[i]) : bitset<MAXW>();
            }
        }
        cur.swap(nxt);
    }
    int ans = 0;
    for (int i = 0; i < H; ++i) ans += (int)cur[i].count();
    cout << ans << '\n';
    return 0;
}

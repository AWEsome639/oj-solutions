#include <bits/stdc++.h>
using namespace std;

// ABC275 C: every pawn position is a potential square vertex. Enumerate all
// ordered pairs (p,q) of distinct pawns as an oriented side. Rotating the
// vector p->q by 90 degrees gives rot=(-dy,dx); the square then has the other
// two vertices q+rot and p+rot. Each square is found exactly once for each of
// its 4 directed sides, so the total count divided by 4 is the answer.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<string> S(9);
    for (int i = 0; i < 9; ++i) cin >> S[i];
    vector<pair<int, int> > pawns;
    for (int r = 0; r < 9; ++r)
        for (int c = 0; c < 9; ++c)
            if (S[r][c] == '#') pawns.push_back(make_pair(r, c));
    int n = (int)pawns.size();
    int cnt = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (i == j) continue;
            int r1 = pawns[i].first, c1 = pawns[i].second;
            int r2 = pawns[j].first, c2 = pawns[j].second;
            int dr = r2 - r1, dc = c2 - c1;
            int r3 = r1 - dc, c3 = c1 + dr;   // p + rot
            int r4 = r2 - dc, c4 = c2 + dr;   // q + rot
            if (r3 < 0 || r3 >= 9 || c3 < 0 || c3 >= 9) continue;
            if (r4 < 0 || r4 >= 9 || c4 < 0 || c4 >= 9) continue;
            if (S[r3][c3] == '#' && S[r4][c4] == '#') ++cnt;
        }
    }
    cout << cnt / 4 << '\n';
    return 0;
}

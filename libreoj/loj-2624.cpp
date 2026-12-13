#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ULL;

int n;
ULL BCOL = 131, BROW = 137;
vector<vector<ULL>> prefA, prefB, pw;

ULL seg(const vector<vector<ULL>>& pref, int i, int l, int r) {
    ULL v = pref[i][r];
    if (l > 0) v -= pref[i][l - 1] * pw[1][r - l + 1];
    return v;
}

ULL squareHash(const vector<vector<ULL>>& pref, int i, int j, int s) {
    ULL h = 0;
    for (int r = 0; r < s; r++) {
        ULL rh = seg(pref, i + r, j, j + s - 1);
        h = h * BROW + rh;
    }
    return h;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    vector<vector<ULL>> A(n, vector<ULL>(n)), B(n, vector<ULL>(n));
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) cin >> A[i][j];
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) cin >> B[i][j];

    pw.assign(2, vector<ULL>(n + 1));
    pw[0][0] = pw[1][0] = 1;
    for (int k = 1; k <= n; k++) {
        pw[0][k] = pw[0][k - 1] * BROW;
        pw[1][k] = pw[1][k - 1] * BCOL;
    }

    auto buildPref = [&](const vector<vector<ULL>>& M, vector<vector<ULL>>& pref) {
        pref.assign(n, vector<ULL>(n));
        for (int i = 0; i < n; i++) {
            pref[i][0] = M[i][0];
            for (int j = 1; j < n; j++) pref[i][j] = pref[i][j - 1] * BCOL + M[i][j];
        }
    };
    buildPref(A, prefA);
    buildPref(B, prefB);

    for (int s = n; s >= 1; s--) {
        unordered_set<ULL> sa;
        for (int i = 0; i + s <= n; i++)
            for (int j = 0; j + s <= n; j++)
                sa.insert(squareHash(prefA, i, j, s));
        bool found = false;
        for (int i = 0; i + s <= n; i++) {
            for (int j = 0; j + s <= n; j++) {
                if (sa.count(squareHash(prefB, i, j, s))) { found = true; break; }
            }
            if (found) break;
        }
        if (found) { cout << s << "\n"; return 0; }
    }
    cout << 0 << "\n";
    return 0;
}
// Time: O(n^3), Memory: O(n^2)

#include <bits/stdc++.h>
using namespace std;

static int inversions(const vector<int>& p) {
    int n = (int)p.size(), cnt = 0;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            if (p[i] > p[j]) ++cnt;
    return cnt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int H, W;
    if (!(cin >> H >> W)) return 0;
    vector<vector<long long>> A(H, vector<long long>(W)), B(H, vector<long long>(W));
    for (int i = 0; i < H; ++i)
        for (int j = 0; j < W; ++j) cin >> A[i][j];
    for (int i = 0; i < H; ++i)
        for (int j = 0; j < W; ++j) cin >> B[i][j];

    vector<int> rp(H), cp(W);
    iota(rp.begin(), rp.end(), 0);
    iota(cp.begin(), cp.end(), 0);
    int best = INT_MAX;
    do {
        do {
            bool ok = true;
            for (int i = 0; i < H && ok; ++i) {
                for (int j = 0; j < W; ++j) {
                    if (A[rp[i]][cp[j]] != B[i][j]) {
                        ok = false;
                        break;
                    }
                }
            }
            if (ok) best = min(best, inversions(rp) + inversions(cp));
        } while (next_permutation(cp.begin(), cp.end()));
        iota(cp.begin(), cp.end(), 0);
    } while (next_permutation(rp.begin(), rp.end()));
    cout << (best == INT_MAX ? -1 : best) << '\n';
    return 0;
}

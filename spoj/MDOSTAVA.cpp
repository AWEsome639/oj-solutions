#include <bits/stdc++.h>
using namespace std;
struct Seg { int r1, c1, r2, c2; };
int main() {
    ios::sync_with_stdio(false);
    int R, C;
    while (cin >> R >> C) {
        vector<vector<int>> pref(R, vector<int>(C + 1, 0));
        for (int r = 0; r < R; r++) {
            for (int c = 0; c < C; c++) {
                int x; cin >> x;
                pref[r][c+1] = pref[r][c] + x;
            }
        }
        int D; cin >> D;
        vector<pair<int,int>> dels(D);
        for (int i = 0; i < D; i++) {
            cin >> dels[i].first >> dels[i].second;
            dels[i].first--; dels[i].second--;
        }
        long long total = pref[0][1];
        if (C == 1) {
            vector<long long> colp(R + 1, 0);
            for (int r = 0; r < R; r++) colp[r+1] = colp[r] + pref[r][1];
            int pr = 0;
            for (auto [r, c] : dels) {
                if (r > pr) total += colp[r+1] - colp[pr+1];
                else if (r < pr) total += colp[pr] - colp[r];
                pr = r;
            }
            cout << total << '\n';
            continue;
        }
        vector<Seg> segs;
        segs.reserve(D);
        int pr = 0, pc = 0;
        for (auto [r, c] : dels) {
            segs.push_back({pr, pc, r, c});
            pr = r; pc = c;
        }
        vector<vector<int>> byRow(R);
        for (int i = 0; i < D; i++) byRow[segs[i].r1].push_back(i);
        vector<int> A(R), B(R);
        for (int r = 0; r < R; r++) {
            A[r] = pref[r][C] - pref[r][1];     // L -> R cost (enter cols 1..C-1)
            B[r] = pref[r][C-1] - pref[r][0];   // R -> L cost (enter cols 0..C-2)
        }
        const int V = 2 * R;
        const int INF = 1000000000;
        vector<int> dL(V), dR(V);
        auto compute = [&](int src, vector<int>& d) {
            fill(d.begin(), d.end(), INF);
            d[src] = 0;
            for (int pass = 0; pass < 4; pass++) {
                bool lr = (pass % 2 == 0);
                if (lr) {
                    for (int r = 0; r < R; r++) {
                        int L = 2*r, Rr = 2*r+1;
                        if (r > 0) {
                            int v;
                            v = d[2*(r-1)] + pref[r][1];
                            if (v < d[L]) d[L] = v;
                            v = d[2*(r-1)+1] + (pref[r][C] - pref[r][C-1]);
                            if (v < d[Rr]) d[Rr] = v;
                        }
                        int v = d[L] + A[r];
                        if (v < d[Rr]) d[Rr] = v;
                        v = d[Rr] + B[r];
                        if (v < d[L]) d[L] = v;
                    }
                } else {
                    for (int r = R - 1; r >= 0; r--) {
                        int L = 2*r, Rr = 2*r+1;
                        if (r + 1 < R) {
                            int v;
                            v = d[2*(r+1)] + pref[r][1];
                            if (v < d[L]) d[L] = v;
                            v = d[2*(r+1)+1] + (pref[r][C] - pref[r][C-1]);
                            if (v < d[Rr]) d[Rr] = v;
                        }
                        int v = d[L] + A[r];
                        if (v < d[Rr]) d[Rr] = v;
                        v = d[Rr] + B[r];
                        if (v < d[L]) d[L] = v;
                    }
                }
            }
        };
        auto rowSum = [&](int r, int c1, int c2) -> int {
            if (c1 > c2) return 0;
            return pref[r][c2+1] - pref[r][c1];
        };
        for (int r = 0; r < R; r++) {
            if (byRow[r].empty()) continue;
            compute(2*r, dL);
            compute(2*r + 1, dR);
            for (int idx : byRow[r]) {
                const Seg& s = segs[idx];
                long long best = (long long)4e18;
                if (s.r2 == r) {
                    if (s.c2 > s.c1) best = rowSum(r, s.c1+1, s.c2);
                    else if (s.c2 < s.c1) best = rowSum(r, s.c2, s.c1-1);
                    else best = 0;
                }
                long long ls = rowSum(r, 0, s.c1 - 1);
                long long rs = rowSum(r, s.c1 + 1, C - 1);
                long long le = rowSum(s.r2, 1, s.c2);
                long long re = rowSum(s.r2, s.c2, C - 2);
                int r2 = s.r2;
                long long a1 = ls + dL[2*r2] + le;
                long long a2 = ls + dL[2*r2+1] + re;
                long long a3 = rs + dR[2*r2] + le;
                long long a4 = rs + dR[2*r2+1] + re;
                best = min(best, min(min(a1, a2), min(a3, a4)));
                total += best;
            }
        }
        cout << total << '\n';
    }
    return 0;
}

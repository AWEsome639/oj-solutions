#include <bits/stdc++.h>
using namespace std;
struct Grid {
    uint32_t one[32];
    uint32_t zero[32];
};
int n, m;
vector<vector<int>> rowClues, colClues;

static bool solveLine(int L, const vector<int>& clues, const uint8_t state[32], uint32_t &f1, uint32_t &f0) {
    int k = (int)clues.size();
    bool can0[32], can1[32];
    for (int i = 0; i < L; i++) {
        can0[i] = (state[i] != 1);
        can1[i] = (state[i] != 0);
    }
    static bool poss[34][33];
    for (int t = 0; t <= k; t++) for (int p = 0; p <= L; p++) poss[t][p] = false;
    poss[k][L] = true;
    for (int p = L - 1; p >= 0; p--) poss[k][p] = can0[p] && poss[k][p + 1];
    for (int t = k - 1; t >= 0; t--) {
        int len = clues[t];
        poss[t][L] = false;
        for (int p = L - 1; p >= 0; p--) {
            bool ok = false;
            if (can0[p] && poss[t][p + 1]) ok = true;
            if (!ok && p + len <= L) {
                bool all1 = true;
                for (int j = p; j < p + len; j++) if (!can1[j]) { all1 = false; break; }
                if (all1) {
                    if (p + len == L) {
                        if (poss[t + 1][L]) ok = true;
                    } else if (can0[p + len] && poss[t + 1][p + len + 1]) ok = true;
                }
            }
            poss[t][p] = ok;
        }
    }
    if (!poss[0][0]) return false;
    static bool reach[34][33];
    static bool ok0[32], ok1[32];
    for (int t = 0; t <= k; t++) for (int p = 0; p <= L; p++) reach[t][p] = false;
    for (int i = 0; i < L; i++) { ok0[i] = ok1[i] = false; }
    reach[0][0] = true;
    for (int p = 0; p <= L; p++) {
        for (int t = 0; t <= k; t++) {
            if (!reach[t][p]) continue;
            if (t == k) {
                if (poss[k][p]) {
                    for (int j = p; j < L; j++) ok0[j] = true;
                }
                continue;
            }
            // skip cell p as zero
            if (p < L && can0[p] && poss[t][p + 1]) {
                ok0[p] = true;
                reach[t][p + 1] = true;
            }
            int len = clues[t];
            if (p + len <= L) {
                bool all1 = true;
                for (int j = p; j < p + len; j++) if (!can1[j]) { all1 = false; break; }
                if (all1) {
                    bool validNext = false;
                    if (p + len == L) validNext = poss[t + 1][L];
                    else validNext = can0[p + len] && poss[t + 1][p + len + 1];
                    if (validNext) {
                        for (int j = p; j < p + len; j++) ok1[j] = true;
                        if (p + len < L) {
                            ok0[p + len] = true;
                            reach[t + 1][p + len + 1] = true;
                        } else {
                            reach[t + 1][L] = true;
                        }
                    }
                }
            }
        }
    }
    f1 = f0 = 0;
    for (int i = 0; i < L; i++) {
        if (!ok0[i] && !ok1[i]) return false;
        if (ok1[i] && !ok0[i]) f1 |= (1u << i);
        if (ok0[i] && !ok1[i]) f0 |= (1u << i);
    }
    return true;
}

static bool propagate(Grid &g) {
    bool changed = true;
    uint8_t state[32];
    while (changed) {
        changed = false;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                bool o = (g.one[i] >> j) & 1u;
                bool z = (g.zero[i] >> j) & 1u;
                if (o && z) return false;
                state[j] = o ? 1 : (z ? 0 : 2);
            }
            uint32_t f1, f0;
            if (!solveLine(m, rowClues[i], state, f1, f0)) return false;
            uint32_t newOne = g.one[i] | f1;
            uint32_t newZero = g.zero[i] | f0;
            if (newOne & newZero) return false;
            if (newOne != g.one[i] || newZero != g.zero[i]) {
                g.one[i] = newOne; g.zero[i] = newZero; changed = true;
            }
        }
        for (int j = 0; j < m; j++) {
            for (int i = 0; i < n; i++) {
                bool o = (g.one[i] >> j) & 1u;
                bool z = (g.zero[i] >> j) & 1u;
                if (o && z) return false;
                state[i] = o ? 1 : (z ? 0 : 2);
            }
            uint32_t f1, f0;
            if (!solveLine(n, colClues[j], state, f1, f0)) return false;
            for (int i = 0; i < n; i++) {
                uint32_t bit = 1u << j;
                if ((f1 >> i) & 1u) {
                    if (g.zero[i] & bit) return false;
                    if (!(g.one[i] & bit)) { g.one[i] |= bit; changed = true; }
                }
                if ((f0 >> i) & 1u) {
                    if (g.one[i] & bit) return false;
                    if (!(g.zero[i] & bit)) { g.zero[i] |= bit; changed = true; }
                }
            }
        }
    }
    return true;
}

static bool dfsSolve(Grid &g) {
    if (!propagate(g)) return false;
    int bi = -1, bj = -1;
    for (int i = 0; i < n && bi == -1; i++) {
        uint32_t filled = g.one[i] | g.zero[i];
        uint32_t allMask = (m == 32) ? 0xFFFFFFFFu : ((1u << m) - 1u);
        uint32_t unk = allMask & ~filled;
        if (unk) {
            bj = __builtin_ctz(unk);
            bi = i;
        }
    }
    if (bi == -1) return true;
    Grid g1 = g;
    g1.one[bi] |= (1u << bj);
    if (dfsSolve(g1)) { g = g1; return true; }
    Grid g2 = g;
    g2.zero[bi] |= (1u << bj);
    if (dfsSolve(g2)) { g = g2; return true; }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; tc++) {
        cin >> n >> m;
        rowClues.assign(n, {});
        colClues.assign(m, {});
        for (int i = 0; i < n; i++) {
            int x;
            while (cin >> x && x != 0) rowClues[i].push_back(x);
        }
        for (int j = 0; j < m; j++) {
            int x;
            while (cin >> x && x != 0) colClues[j].push_back(x);
        }
        Grid g;
        for (int i = 0; i < 32; i++) { g.one[i] = 0; g.zero[i] = 0; }
        dfsSolve(g);
        if (tc > 0) cout << '\n';
        for (int i = 0; i < n; i++) {
            string s;
            for (int j = 0; j < m; j++) {
                if ((g.one[i] >> j) & 1u) s.push_back('*');
                else if ((g.zero[i] >> j) & 1u) s.push_back('.');
                else s.push_back('.');
            }
            cout << s << '\n';
        }
    }
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
static const int INF = 1000000000;
struct MinMap {
    static const int LG = 18;
    static const int SZ = 1 << LG;
    static const int MASK = SZ - 1;
    static const ull EMPTY = ~0ULL;
    ull keys[SZ];
    int vals[SZ];
    int used[SZ];
    int cnt;
    MinMap() : cnt(0) { memset(keys, 0xFF, sizeof(keys)); }
    inline void clear() {
        for (int i = 0; i < cnt; i++) keys[used[i]] = EMPTY;
        cnt = 0;
    }
    inline void chmin(ull key, int v) {
        ull h = key * 0x9E3779B97F4A7C15ULL;
        h ^= h >> 31;
        int idx = (int)(h & MASK);
        while (true) {
            ull k = keys[idx];
            if (k == EMPTY) {
                keys[idx] = key; vals[idx] = v; used[cnt++] = idx; return;
            }
            if (k == key) {
                if (v < vals[idx]) vals[idx] = v;
                return;
            }
            idx = (idx + 1) & MASK;
        }
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, m;
    while (cin >> n >> m) {
        if (n == 0 && m == 0) break;
        vector<vector<int> > g(n, vector<int>(m));
        for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) cin >> g[i][j];
        if (n < m) { // transpose so number of columns is smaller
            vector<vector<int> > ng(m, vector<int>(n));
            for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) ng[j][i] = g[i][j];
            g.swap(ng);
            swap(n, m);
        }
        int W = m + 1;
        auto decode = [&](ull key, unsigned char lab[], unsigned char col[], int &mask) {
            memset(col, 0, 16);
            int maxl = 0;
            for (int i = 0; i < W; i++) {
                lab[i] = (unsigned char)((key >> (4 * i)) & 15ULL);
                if (lab[i] > maxl) maxl = lab[i];
            }
            for (int l = 1; l <= maxl; l++) {
                col[l] = (unsigned char)((key >> (40 + 2 * (l - 1))) & 3ULL);
            }
            mask = (int)((key >> 60) & 3ULL);
        };
        auto encode = [&](unsigned char lab[], unsigned char col[], int mask) -> ull {
            unsigned char mp[16]; memset(mp, 0, sizeof(mp));
            unsigned char ncol[16]; memset(ncol, 0, sizeof(ncol));
            int nc = 0;
            ull key = 0;
            for (int i = 0; i < W; i++) {
                int v = lab[i];
                if (!v) continue;
                if (!mp[v]) {
                    mp[v] = (unsigned char)(++nc);
                    ncol[nc] = col[v];
                }
                key |= ((ull)mp[v]) << (4 * i);
            }
            for (int l = 1; l <= nc; l++) key |= ((ull)(ncol[l] & 3)) << (40 + 2 * (l - 1));
            key |= ((ull)(mask & 3)) << 60;
            return key;
        };
        auto inside = [&](int r, int c) { return r >= 0 && r < n && c >= 0 && c < m; };
        static MinMap mapA, mapB;
        MinMap *dp = &mapA, *ndp = &mapB;
        dp->clear(); ndp->clear();
        dp->chmin(0ULL, 0);
        for (int r = 0; r < n; r++) {
            for (int c = 0; c < m; c++) {
                ndp->clear();
                int cell = g[r][c];
                bool canR = (c + 1 < m && g[r][c + 1] != 1);
                bool canD = (r + 1 < n && g[r + 1][c] != 1);
                for (int qidx = 0; qidx < dp->cnt; qidx++) {
                    int qslot = dp->used[qidx];
                    ull key = dp->keys[qslot];
                    int cost = dp->vals[qslot];
                    unsigned char lab[12], col[16];
                    int mask;
                    decode(key, lab, col, mask);
                    int U = lab[c], L = lab[m];
                    if (cell == 1) {
                        if (U || L) continue;
                        ndp->chmin(key, cost);
                        continue;
                    }
                    // base arrays with consumed incoming cleared; we'll copy per transition
                    for (int R = 0; R <= 1; R++) {
                        if (R && !canR) continue;
                        for (int D = 0; D <= 1; D++) {
                            if (D && !canD) continue;
                            int deg = (U != 0) + (L != 0) + R + D;
                            unsigned char nl[12], nc[16];
                            memcpy(nl, lab, sizeof(nl));
                            memcpy(nc, col, sizeof(nc));
                            nl[c] = 0; nl[m] = 0;
                            int nmask = mask;
                            bool ok = true;
                            if (cell == 2 || cell == 3) {
                                int ct = cell;
                                if (deg != 1) continue;
                                if (R || D) {
                                    int mx = 0;
                                    for (int i = 0; i < W; i++) if (nl[i] > mx) mx = nl[i];
                                    int nid = mx + 1;
                                    nc[nid] = (unsigned char)ct;
                                    if (D) nl[c] = (unsigned char)nid;
                                    if (R) nl[m] = (unsigned char)nid;
                                } else {
                                    int lbl = U ? U : L;
                                    int existing = nc[lbl];
                                    if (existing == 0) {
                                        // component had two plugs; now one remains with terminal color ct
                                        bool remaining = false;
                                        for (int i = 0; i < W; i++) if (nl[i] == lbl) { remaining = true; break; }
                                        if (!remaining) { ok = false; }
                                        else {
                                            if (nmask & (ct == 2 ? 1 : 2)) ok = false;
                                            nc[lbl] = (unsigned char)ct;
                                        }
                                    } else if (existing == ct) {
                                        // connect the two terminals of same color
                                        bool remaining = false;
                                        for (int i = 0; i < W; i++) if (nl[i] == lbl) { remaining = true; break; }
                                        if (remaining) { ok = false; }
                                        int bit = (ct == 2 ? 1 : 2);
                                        if (nmask & bit) ok = false;
                                        else nmask |= bit;
                                    } else {
                                        ok = false;
                                    }
                                }
                            } else {
                                // nonterminal: degree 0 or 2
                                if (deg == 0) {
                                    // nothing
                                } else if (deg == 2) {
                                    int inc = (U != 0) + (L != 0);
                                    if (inc == 2) {
                                        int a = U, b = L;
                                        if (a == b) ok = false;
                                        else {
                                            int ca = nc[a], cb = nc[b];
                                            if (ca == 0 && cb == 0) {
                                                for (int i = 0; i < W; i++) if (nl[i] == b) nl[i] = (unsigned char)a;
                                                nc[a] = 0;
                                            } else if (ca != 0 && cb == 0) {
                                                for (int i = 0; i < W; i++) if (nl[i] == b) nl[i] = (unsigned char)a;
                                                nc[b] = 0;
                                            } else if (ca == 0 && cb != 0) {
                                                for (int i = 0; i < W; i++) if (nl[i] == a) nl[i] = (unsigned char)b;
                                                nc[a] = 0;
                                            } else { // both non-zero colors
                                                if (ca != cb) ok = false;
                                                else {
                                                    bool remA = false, remB = false;
                                                    for (int i = 0; i < W; i++) {
                                                        if (nl[i] == a) remA = true;
                                                        if (nl[i] == b) remB = true;
                                                    }
                                                    if (remA || remB) ok = false;
                                                    int bit = (ca == 2 ? 1 : 2);
                                                    if (nmask & bit) ok = false;
                                                    else nmask |= bit;
                                                    nc[a] = nc[b] = 0;
                                                }
                                            }
                                        }
                                    } else if (inc == 1) {
                                        int lbl = U ? U : L;
                                        if (D) nl[c] = (unsigned char)lbl;
                                        if (R) nl[m] = (unsigned char)lbl;
                                    } else { // inc=0,out=2
                                        int mx = 0;
                                        for (int i = 0; i < W; i++) if (nl[i] > mx) mx = nl[i];
                                        int nid = mx + 1;
                                        nc[nid] = 0;
                                        nl[c] = (unsigned char)nid;
                                        nl[m] = (unsigned char)nid;
                                    }
                                } else ok = false;
                            }
                            if (!ok) continue;
                            ull nk = encode(nl, nc, nmask);
                            ndp->chmin(nk, cost + R + D);
                        }
                    }
                }
                swap(dp, ndp);
            }
        }
        ull target = 3ULL << 60;
        int ans = -1;
        for (int i = 0; i < dp->cnt; i++) {
            int slot = dp->used[i];
            if (dp->keys[slot] == target) { ans = dp->vals[slot]; break; }
        }
        if (ans < 0) cout << "0\n"; else cout << ans << '\n';
    }
    return 0;
}

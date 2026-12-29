#include <bits/stdc++.h>
using namespace std;
typedef unsigned int u32;
typedef long long ll;
static const ll MOD = 1000000007LL;
struct Trans {
    unsigned short out[4];
    unsigned char cnt;
};
struct Tables {
    int n, W, S;
    vector<array<unsigned char, 8> > slots;
    vector<vector<vector<vector<Trans> > > > trans; // [c][canR][canD][state]
    vector<vector<unsigned short> > blocked; // [c] list of state ids with slot c=0 and slot n=0
    bool built;
    Tables() : built(false) {}
};
static Tables tables[8];

static void genStatesRec(int W, int pos, int maxl, int counts[], int singles, int arr[], vector<array<unsigned char,8> > &out) {
    if (pos == W) {
        int singlesFinal = 0;
        for (int l = 1; l <= maxl; l++) if (counts[l] == 1) singlesFinal++;
        if (singlesFinal > 2) return;
        array<unsigned char,8> a;
        for (int i = 0; i < 8; i++) a[i] = (unsigned char)(i < W ? arr[i] : 0);
        out.push_back(a);
        return;
    }
    arr[pos] = 0;
    genStatesRec(W, pos + 1, maxl, counts, singles, arr, out);
    for (int l = 1; l <= maxl; l++) {
        if (counts[l] == 1) {
            counts[l] = 2;
            arr[pos] = l;
            genStatesRec(W, pos + 1, maxl, counts, singles, arr, out);
            counts[l] = 1;
        }
    }
    {
        int nl = maxl + 1;
        counts[nl] = 1;
        arr[pos] = nl;
        genStatesRec(W, pos + 1, nl, counts, singles, arr, out);
        counts[nl] = 0;
    }
}
static inline u32 encodeArr(const unsigned char *a, int W) {
    u32 k = 0;
    for (int i = 0; i < W; i++) k |= ((u32)a[i]) << (4 * i);
    return k;
}
static void genOutputs(const array<unsigned char,8> &sarr, int W, int c, int n,
                       bool canR, bool canD, vector<u32> &outs) {
    int U = sarr[c], L = sarr[n];
    unsigned char base[8];
    for (int i = 0; i < W; i++) base[i] = sarr[i];
    base[c] = 0; base[n] = 0;
    for (int R = 0; R <= 1; R++) {
        if (R && !canR) continue;
        for (int D = 0; D <= 1; D++) {
            if (D && !canD) continue;
            int deg = (U != 0) + (L != 0) + R + D;
            if (deg < 1 || deg > 2) continue;
            unsigned char t[8];
            for (int i = 0; i < W; i++) t[i] = base[i];
            bool ok = true;
            if (deg == 1) {
                if (R || D) {
                    int mx = 0;
                    for (int i = 0; i < W; i++) if (t[i] > mx) mx = t[i];
                    int nl = mx + 1;
                    if (D) t[c] = (unsigned char)nl;
                    if (R) t[n] = (unsigned char)nl;
                } else {
                    int lbl = U ? U : L;
                    bool any = false;
                    for (int i = 0; i < W; i++) if (t[i] == lbl) { any = true; break; }
                    if (!any) {
                        for (int i = 0; i < W; i++) if (t[i]) { ok = false; break; }
                    }
                }
            } else {
                int inc = (U != 0) + (L != 0);
                if (inc == 2) {
                    if (U == L) ok = false;
                    else {
                        int a = U, b = L;
                        for (int i = 0; i < W; i++) if (t[i] == b) t[i] = (unsigned char)a;
                        bool any = false;
                        for (int i = 0; i < W; i++) if (t[i] == a) { any = true; break; }
                        if (!any) {
                            for (int i = 0; i < W; i++) if (t[i]) { ok = false; break; }
                        }
                    }
                } else if (inc == 1) {
                    int lbl = U ? U : L;
                    if (D) t[c] = (unsigned char)lbl;
                    if (R) t[n] = (unsigned char)lbl;
                } else {
                    int mx = 0;
                    for (int i = 0; i < W; i++) if (t[i] > mx) mx = t[i];
                    int nl = mx + 1;
                    t[c] = (unsigned char)nl; t[n] = (unsigned char)nl;
                }
            }
            if (!ok) continue;
            // canonicalize, compute key, singles
            unsigned char mp[10]; memset(mp, 0, sizeof(mp));
            unsigned char occ[8]; memset(occ, 0, sizeof(occ));
            int nxt = 1, singles = 0;
            u32 nk = 0;
            for (int i = 0; i < W; i++) {
                int v = t[i];
                if (v) {
                    unsigned char mv = mp[v];
                    if (!mv) { mv = (unsigned char)nxt++; mp[v] = mv; }
                    unsigned char oc = occ[mv];
                    if (oc == 0) singles++;
                    else if (oc == 1) singles--;
                    occ[mv] = (unsigned char)(oc + 1);
                    nk |= ((u32)mv) << (4 * i);
                }
            }
            if (nk != 0 && singles > 2) continue;
            outs.push_back(nk);
        }
    }
}
static void buildTables(int n) {
    Tables &tb = tables[n];
    if (tb.built) return;
    tb.n = n;
    int W = n + 1;
    tb.W = W;
    int counts[12]; memset(counts, 0, sizeof(counts));
    int arr[8]; memset(arr, 0, sizeof(arr));
    genStatesRec(W, 0, 0, counts, 0, arr, tb.slots);
    // Ensure zero state is id 0
    if (!(tb.slots[0][0] == 0 && encodeArr(tb.slots[0].data(), W) == 0)) {
        for (int i = 0; i < (int)tb.slots.size(); i++) {
            if (encodeArr(tb.slots[i].data(), W) == 0) {
                swap(tb.slots[0], tb.slots[i]); break;
            }
        }
    }
    tb.S = (int)tb.slots.size();
    unordered_map<u32, int> idMap;
    idMap.reserve(tb.S * 2);
    for (int i = 0; i < tb.S; i++) idMap[encodeArr(tb.slots[i].data(), W)] = i;
    tb.trans.resize(n);
    for (int c = 0; c < n; c++) {
        tb.trans[c].resize(2);
        for (int cr = 0; cr < 2; cr++) {
            tb.trans[c][cr].resize(2);
            for (int cd = 0; cd < 2; cd++) {
                tb.trans[c][cr][cd].resize(tb.S);
                vector<u32> outs; outs.reserve(4);
                for (int sid = 0; sid < tb.S; sid++) {
                    outs.clear();
                    genOutputs(tb.slots[sid], W, c, n, cr != 0, cd != 0, outs);
                    Trans &tr = tb.trans[c][cr][cd][sid];
                    tr.cnt = 0;
                    for (u32 k : outs) {
                        if (tr.cnt >= 4) break;
                        auto it = idMap.find(k);
                        if (it != idMap.end()) tr.out[tr.cnt++] = (unsigned short)it->second;
                    }
                }
            }
        }
    }
    tb.blocked.resize(n);
    for (int c = 0; c < n; c++) {
        for (int sid = 0; sid < tb.S; sid++) {
            if (tb.slots[sid][c] == 0 && tb.slots[sid][n] == 0) tb.blocked[c].push_back((unsigned short)sid);
        }
    }
    tb.built = true;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int m, n;
    while (cin >> m >> n) {
        if (m == 0 && n == 0) break;
        vector<string> g(m);
        for (int i = 0; i < m; i++) cin >> g[i];
        if (m < n) {
            vector<string> ng(n, string(m, '*'));
            for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) ng[j][i] = g[i][j];
            g.swap(ng);
            swap(m, n);
        }
        int totalFree = 0;
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (g[i][j] == '.') totalFree++;
        if (totalFree == 0) { cout << "0\n"; continue; }
        if (totalFree == 1) { cout << "1\n"; continue; }
        buildTables(n);
        Tables &tb = tables[n];
        int rem[104][8];
        {
            int acc = 0;
            for (int i = m - 1; i >= 0; i--) {
                for (int j = n - 1; j >= 0; j--) {
                    if (g[i][j] == '.') acc++;
                    rem[i][j] = acc;
                }
            }
        }
        int S = tb.S;
        vector<ll> cur(S, 0), nxt(S, 0);
        cur[0] = 1;
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                fill(nxt.begin(), nxt.end(), 0);
                bool isFree = (g[r][c] == '.');
                if (!isFree) {
                    const vector<unsigned short> &bl = tb.blocked[c];
                    for (size_t k = 0; k < bl.size(); k++) {
                        int id = bl[k];
                        if (cur[id]) nxt[id] = cur[id];
                    }
                } else {
                    bool isLast = (rem[r][c] == 1);
                    bool canR = c + 1 < n && g[r][c + 1] == '.';
                    bool canD = r + 1 < m && g[r + 1][c] == '.';
                    const vector<Trans> &trs = tb.trans[c][canR ? 1 : 0][canD ? 1 : 0];
                    for (int id = 0; id < S; id++) {
                        ll ways = cur[id];
                        if (!ways) continue;
                        const Trans &tr = trs[id];
                        for (int k = 0; k < tr.cnt; k++) {
                            int out = tr.out[k];
                            if (out == 0 && !isLast) continue;
                            ll nv = nxt[out] + ways;
                            if (nv >= MOD) nv -= MOD;
                            nxt[out] = nv;
                        }
                    }
                }
                cur.swap(nxt);
            }
        }
        ll ans = cur[0] * 2 % MOD;
        cout << ans << '\n';
    }
    return 0;
}

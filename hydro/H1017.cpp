#pragma GCC optimize("O3","unroll-loops")
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll NEG = -(1LL << 60);

struct Item { int w, v; };
static bool cmpItem(const Item& a, const Item& b) {
    if (a.w != b.w) return a.w < b.w;
    return a.v > b.v;
}

// ---- fast input ----
static char ibuf[1 << 20];
static size_t ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos >= ilen) { ilen = fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (!ilen) return -1; }
    return (unsigned char)ibuf[ipos++];
}
static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

// ---- SMAWK scratch ----
static const ll* Gptr;
static const ll* SEptr;
static vector<int>* ansPtr;
static inline ll evalM(int row, int col) {
    if (col > row) return NEG - col;
    return Gptr[col] + SEptr[row - col];
}

static vector<int> arena;
static int arenaTop;

static void smawk(const int* rows, int nr, const int* cols, int nc) {
    if (nr <= 0) return;
    int save = arenaTop;
    int cap = nr < nc ? nr : nc;
    int* red = arena.data() + arenaTop;
    arenaTop += cap + 2;
    int rn = 0;
    for (int ci = 0; ci < nc; ci++) {
        int col = cols[ci];
        while (rn > 0) {
            int row = rows[rn - 1];
            if (evalM(row, col) >= evalM(row, red[rn - 1])) rn--;
            else break;
        }
        if (rn < nr) red[rn++] = col;
    }
    vector<int>& ans = *ansPtr;
    if (nr == 1) {
        ans[rows[0]] = red[0];
        arenaTop = save;
        return;
    }
    int on = nr / 2;
    int* odd = arena.data() + arenaTop;
    arenaTop += on + 2;
    for (int i = 1, k = 0; i < nr; i += 2, k++) odd[k] = rows[i];
    smawk(odd, on, red, rn);
    int ptr = 0;
    int lo = 0;
    for (int i = 0; i < nr; i += 2) {
        int row = rows[i];
        int hi;
        if (i + 1 < nr) {
            int target = ans[rows[i + 1]];
            while (red[ptr] != target) ptr++;
            hi = ptr;
        } else hi = rn - 1;
        int bcol = red[lo];
        ll bval = evalM(row, bcol);
        for (int p = lo + 1; p <= hi; p++) {
            int col = red[p];
            ll v = evalM(row, col);
            if (v >= bval) { bval = v; bcol = col; }
        }
        ans[row] = bcol;
        lo = hi;
    }
    arenaTop = save;
}

int main() {
    int n = readInt(), m = readInt();
    if (n <= 0 && m <= 0) return 0;
    vector<Item> items;
    items.reserve(n);
    for (int i = 0; i < n; i++) {
        int w = readInt(), v = readInt();
        items.push_back({w, v});
    }
    sort(items.begin(), items.end(), cmpItem);

    vector<ll> dp(m + 1, 0), ndp(m + 1, 0);
    vector<ll> G(m + 2), SE(m + 2);
    vector<int> ans(m + 2), rowsArr(m + 2), colsArr(m + 2);
    arena.resize((size_t)4 * (m + 2) + 1000);
    Gptr = G.data(); SEptr = SE.data(); ansPtr = &ans;

    int idx = 0;
    while (idx < n) {
        int w = items[idx].w;
        int j = idx;
        while (j < n && items[j].w == w) j++;
        if (w > m) break;
        int k = j - idx;
        int maxT = m / w;
        int kk = k < maxT ? k : maxT;
        // prefix sums of top kk values (already sorted desc)
        SE[0] = 0;
        ll pref = 0;
        for (int t = 1; t <= kk; t++) {
            pref += items[idx + t - 1].v;
            SE[t] = pref;
        }
        for (int t = kk + 1; t <= maxT; t++) SE[t] = pref - (ll)(t - kk);

        // ndp = dp for capacities that cannot take this item
        memcpy(ndp.data(), dp.data(), (size_t)(m + 1) * sizeof(ll));
        int maxR = m - w;
        int rEnd = w - 1 < maxR ? w - 1 : maxR;
        for (int r = 0; r <= rEnd; r++) {
            int L = (m - r) / w + 1;
            int p = r;
            for (int t = 0; t < L; t++) { G[t] = dp[p]; p += w; }
            for (int t = 0; t < L; t++) { rowsArr[t] = t; colsArr[t] = t; }
            arenaTop = 0;
            smawk(rowsArr.data(), L, colsArr.data(), L);
            p = r;
            for (int t = 0; t < L; t++) {
                int ci = ans[t];
                ndp[p] = G[ci] + SE[t - ci];
                p += w;
            }
        }
        dp.swap(ndp);
        idx = j;
    }
    // output with fast buffering in chunks
    {
        string out;
        out.reserve(1 << 20);
        char buf[32];
        for (int c = 1; c <= m; c++) {
            int len = snprintf(buf, sizeof(buf), "%lld\n", dp[c]);
            out.append(buf, len);
            if (out.size() >= (1u << 20)) { fwrite(out.data(), 1, out.size(), stdout); out.clear(); }
        }
        if (!out.empty()) fwrite(out.data(), 1, out.size(), stdout);
    }
    return 0;
}

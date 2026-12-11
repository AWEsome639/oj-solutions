#include <bits/stdc++.h>
using namespace std;

// bzoj-P4184 shallot
//
// A value v is inserted at time l and removed at time r.  The removal happens
// at time r, so v is alive exactly on [l, r-1].  Insert every value into the
// canonical nodes of a segment tree over the time axis [1, n]; then DFS the
// tree carrying a rollback linear basis.  A leaf t sees exactly the values
// alive at time t, and the answer is the maximum subset xor of the basis.
//
// Complexity: O(n log n * B) with B = 31, memory O(n log n).

static const int MAXN = 500005;

static int n;
static int a[MAXN + 1];
static int S;                 // power of two, >= n
static vector<int> cnt;       // number of values per segment tree node
static vector<int> beg;       // CSR begin offsets, size 2*S+1
static vector<int> vals;      // CSR payload
static vector<int> cur;       // fill cursors for CSR

static unsigned int bas[31];  // linear basis, bas[b] has highest bit b
static int stk[64];           // rollback stack of occupied bit positions
static int sp = 0;

struct Interval {
    int l, r, v;
};

static void rangeCount(int l, int r) {
    for (l += S - 1, r += S - 1; l <= r; l >>= 1, r >>= 1) {
        if (l & 1) { ++cnt[l]; ++l; }
        if (!(r & 1)) { ++cnt[r]; --r; }
    }
}

static void rangeFill(int l, int r, int v) {
    for (l += S - 1, r += S - 1; l <= r; l >>= 1, r >>= 1) {
        if (l & 1) { vals[cur[l]++] = v; ++l; }
        if (!(r & 1)) { vals[cur[r]++] = v; --r; }
    }
}

static inline void basisInsert(unsigned int x) {
    for (int b = 30; b >= 0; --b) {
        if (((x >> b) & 1u) == 0u) continue;
        if (bas[b] == 0u) { bas[b] = x; stk[sp++] = b; return; }
        x ^= bas[b];
    }
}

static void dfs(int node) {
    int saved = sp;
    for (int i = beg[node]; i < beg[node + 1]; ++i) basisInsert((unsigned int)vals[i]);
    if (node >= S) {
        int t = node - S + 1;
        if (t <= n) {
            unsigned int ans = 0;
            for (int b = 30; b >= 0; --b) {
                unsigned int cand = ans ^ bas[b];
                if (cand > ans) ans = cand;
            }
            printf("%u\n", ans);
        }
    } else {
        dfs(node << 1);
        dfs(node << 1 | 1);
    }
    while (sp > saved) bas[stk[--sp]] = 0u;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);
    S = 1;
    while (S < n) S <<= 1;
    cnt.assign(2 * S, 0);
    // Build the alive interval of every value: group equal |a[i]| by time.
    vector<pair<int, int> > ev;
    ev.reserve(n);
    for (int i = 1; i <= n; ++i) {
        int v = a[i] < 0 ? -a[i] : a[i];
        if (v == 0) continue;
        ev.push_back(make_pair(v, i));
    }
    sort(ev.begin(), ev.end());
    vector<Interval> iv;
    iv.reserve(n / 2 + 1);
    for (size_t i = 0; i < ev.size(); ) {
        size_t j = i;
        int pos = -1, neg = -1;
        while (j < ev.size() && ev[j].first == ev[i].first) {
            int t = ev[j].second;
            if (a[t] > 0) pos = t; else neg = t;
            ++j;
        }
        if (pos > 0) {
            int r = (neg > pos) ? neg - 1 : n;
            if (r >= pos) {
                Interval it;
                it.l = pos; it.r = r; it.v = ev[i].first;
                iv.push_back(it);
            }
        }
        i = j;
    }
    for (size_t i = 0; i < iv.size(); ++i) rangeCount(iv[i].l, iv[i].r);
    beg.assign(2 * S + 1, 0);
    for (int i = 0; i < 2 * S; ++i) beg[i + 1] = beg[i] + cnt[i];
    vals.assign(beg[2 * S], 0);
    cur = beg;
    for (size_t i = 0; i < iv.size(); ++i) rangeFill(iv[i].l, iv[i].r, iv[i].v);
    dfs(1);
    return 0;
}

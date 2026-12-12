#include <bits/stdc++.h>
using namespace std;

// bzoj P3489 A simple rmq problem  (ID 3039, 4000ms / 600MiB, ONLINE queries)
// For a query [l,r]: find the largest value that occurs exactly once inside.
// For every position i define L[i] = previous position with equal value (0 if none),
// R[i] = next position with equal value (n+1 if none).  Then i is a valid
// "unique occurrence" for [l,r] iff
//        l <= i <= r  and  L[i] < l  and  r < R[i].
// So each i is a 3D point (i, L[i], R[i]) with weight a[i] and a query is the
// maximum weight point inside the box [l,r] x [0,l-1] x [r+1,n+1].
// KD-tree on the 3 points, pruning by (bounding box, subtree max weight).

static const int MAXN = 100005;
int n, m;
int p0[MAXN], p1[MAXN], p2[MAXN];            // point coords: i, L[i], R[i]
long long pw[MAXN];                          // weight a[i]
long long mx[MAXN];                          // max weight inside subtree
int lc[MAXN], rc[MAXN];
int bx0[MAXN], bx1[MAXN], bx2[MAXN];         // bounding box: min of each coord
int bX0[MAXN], bX1[MAXN], bX2[MAXN];         // bounding box: max of each coord
int idx[MAXN];
int tot;

// fast input
static char *ibuf;
static size_t ipos, ilen;
static inline long long rdll() {
    while (ipos < ilen && (ibuf[ipos] < '0' || ibuf[ipos] > '9') && ibuf[ipos] != '-') ++ipos;
    long long sgn = 1;
    if (ipos < ilen && ibuf[ipos] == '-') { sgn = -1; ++ipos; }
    long long x = 0;
    while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') {
        x = x * 10 + (ibuf[ipos] - '0');
        ++ipos;
    }
    return x * sgn;
}

void pull(int u, int v) {
    if (bx0[v] < bx0[u]) bx0[u] = bx0[v];
    if (bX0[v] > bX0[u]) bX0[u] = bX0[v];
    if (bx1[v] < bx1[u]) bx1[u] = bx1[v];
    if (bX1[v] > bX1[u]) bX1[u] = bX1[v];
    if (bx2[v] < bx2[u]) bx2[u] = bx2[v];
    if (bX2[v] > bX2[u]) bX2[u] = bX2[v];
    if (mx[v] > mx[u]) mx[u] = mx[v];
}

int build(int lo, int hi) {
    if (lo > hi) return 0;
    int mid = (lo + hi) >> 1;
    // choose the dimension with the largest spread for the split
    int mn0 = p0[idx[lo]], MX0 = p0[idx[lo]];
    int mn1 = p1[idx[lo]], MX1 = p1[idx[lo]];
    int mn2 = p2[idx[lo]], MX2 = p2[idx[lo]];
    for (int k = lo + 1; k <= hi; ++k) {
        int t = idx[k];
        if (p0[t] < mn0) mn0 = p0[t];
        if (p0[t] > MX0) MX0 = p0[t];
        if (p1[t] < mn1) mn1 = p1[t];
        if (p1[t] > MX1) MX1 = p1[t];
        if (p2[t] < mn2) mn2 = p2[t];
        if (p2[t] > MX2) MX2 = p2[t];
    }
    int s0 = MX0 - mn0, s1 = MX1 - mn1, s2 = MX2 - mn2;
    int dim = 0, best = s0;
    if (s1 > best) { best = s1; dim = 1; }
    if (s2 > best) { best = s2; dim = 2; }
    if (dim == 0)
        nth_element(idx + lo, idx + mid, idx + hi + 1, [](int x, int y) { return p0[x] < p0[y]; });
    else if (dim == 1)
        nth_element(idx + lo, idx + mid, idx + hi + 1, [](int x, int y) { return p1[x] < p1[y]; });
    else
        nth_element(idx + lo, idx + mid, idx + hi + 1, [](int x, int y) { return p2[x] < p2[y]; });
    int u = idx[mid];
    bx0[u] = bX0[u] = p0[u];
    bx1[u] = bX1[u] = p1[u];
    bx2[u] = bX2[u] = p2[u];
    mx[u] = pw[u];
    lc[u] = build(lo, mid - 1);
    rc[u] = build(mid + 1, hi);
    if (lc[u]) pull(u, lc[u]);
    if (rc[u]) pull(u, rc[u]);
    return u;
}

int ql, qr;
long long ans;

void query(int u) {
    if (!u) return;
    if (mx[u] <= ans) return;                       // weight pruning
    if (bX0[u] < ql || bx0[u] > qr) return;         // index range disjoint
    if (bx1[u] > ql - 1) return;                    // min L too large
    if (bX2[u] < qr + 1) return;                    // max R too small
    if (bx0[u] >= ql && bX0[u] <= qr && bX1[u] <= ql - 1 && bx2[u] >= qr + 1) {
        ans = mx[u];                                // whole box inside query box
        return;
    }
    if (p0[u] >= ql && p0[u] <= qr && p1[u] <= ql - 1 && p2[u] >= qr + 1 && pw[u] > ans)
        ans = pw[u];
    query(lc[u]);
    query(rc[u]);
}

int main() {
    ibuf = (char *)malloc(1 << 26);
    ilen = fread(ibuf, 1, 1 << 26, stdin);
    ipos = 0;
    if (ilen < 2) return 0;                          // empty input: exit 0
    n = (int)rdll();
    m = (int)rdll();
    if (n <= 0) {
        for (int t = 0; t < m; ++t) printf("0\n");
        return 0;
    }
    for (int i = 1; i <= n; ++i) pw[i] = rdll();
    for (int i = 1; i <= n; ++i) idx[i] = i;
    sort(idx + 1, idx + n + 1, [](int x, int y) {
        if (pw[x] != pw[y]) return pw[x] < pw[y];
        return x < y;
    });
    for (int k = 1; k <= n; ++k) {
        int i = idx[k];
        if (k > 1 && pw[idx[k - 1]] == pw[i]) p1[i] = idx[k - 1]; else p1[i] = 0;
        if (k < n && pw[idx[k + 1]] == pw[i]) p2[i] = idx[k + 1]; else p2[i] = n + 1;
        p0[i] = i;
    }
    for (int i = 1; i <= n; ++i) idx[i] = i;
    tot = build(1, n);
    long long lastans = 0;
    for (int t = 0; t < m; ++t) {
        long long x = rdll(), y = rdll();
        long long l = ((x + lastans) % n + n) % n + 1;
        long long r = ((y + lastans) % n + n) % n + 1;
        if (l > r) swap(l, r);
        ql = (int)l;
        qr = (int)r;
        ans = 0;
        query(tot);
        printf("%lld\n", ans);
        lastans = ans;
    }
    return 0;
}

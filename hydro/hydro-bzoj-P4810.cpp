// BZOJ 4810 [Ynoi2017] You Nai's Cornfield
// Mo's algorithm over the query range.  The window keeps cnt[value] plus two
// bitsets: s1 has bit v set when value v occurs, s2 has bit (MAXV - v) set when
// value v occurs (the mirrored copy used for sums).  Difference and sum queries
// become a shifted AND of two bitsets, product queries enumerate divisors and
// quotient queries are answered per x: either offline with a two pointer
// minimal-right-end table (worth it when many queries share the same x) or by
// enumerating the multiples while the window is live.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <algorithm>
#include <cmath>

typedef unsigned long long u64;

static const int MAXV = 100000;
static const int W = (MAXV + 1 + 63) / 64;
static const int MAXN = 100005;

static int n, m;
static int a[MAXN];
static int cnt[MAXN];
static u64 s1[W + 2], s2[W + 2];

struct Query {
    int l, r, x, opt, id;
};
static Query qs[MAXN];
static int order[MAXN];
static int ans[MAXN];

static int cnt2[MAXN];
static int bestR[MAXN];
static int smallAns[MAXN];

static inline void addVal(int v) {
    if (cnt[v]++ == 0) {
        s1[v >> 6] |= 1ULL << (v & 63);
        int u = MAXV - v;
        s2[u >> 6] |= 1ULL << (u & 63);
    }
}
static inline void remVal(int v) {
    if (--cnt[v] == 0) {
        s1[v >> 6] &= ~(1ULL << (v & 63));
        int u = MAXV - v;
        s2[u >> 6] &= ~(1ULL << (u & 63));
    }
}

// exists a value v with both v and v + x present
static inline bool hasDiff(int x) {
    int q = x >> 6;
    int r = x & 63;
    int lim = W - q;
    for (int i = 0; i < lim; ++i) {
        int j = i + q;
        u64 t = s1[j] >> r;
        if (r && j + 1 < W) t |= s1[j + 1] << (64 - r);
        if (s1[i] & t) return true;
    }
    return false;
}

// exists a value v with both v and x - v present
static inline bool hasSum(int x) {
    if (x <= MAXV) {
        int sh = MAXV - x;
        int q = sh >> 6;
        int r = sh & 63;
        int lim = W - q;
        for (int i = 0; i < lim; ++i) {
            int j = i + q;
            u64 t = s2[j] >> r;
            if (r && j + 1 < W) t |= s2[j + 1] << (64 - r);
            if (s1[i] & t) return true;
        }
    } else {
        int xp = x - MAXV;
        int q = xp >> 6;
        int r = xp & 63;
        int lim = W - q;
        for (int i = 0; i < lim; ++i) {
            int j = i + q;
            u64 t = s1[j] >> r;
            if (r && j + 1 < W) t |= s1[j + 1] << (64 - r);
            if (s2[i] & t) return true;
        }
    }
    return false;
}

static inline bool hasProduct(int x) {
    for (int d = 1; (long long)d * d <= x; ++d) {
        if (x % d == 0) {
            int e = x / d;
            if (cnt[d] > 0 && cnt[e] > 0) return true;
        }
    }
    return false;
}

// two pointer table for quotient x: bestR[l] = smallest r with a valid pair
static void buildQuot(int x) {
    memset(cnt2, 0, sizeof(int) * (MAXV + 1));
    int pairs = 0;
    int r = 0;
    for (int l = 1; l <= n; ++l) {
        while (r < n && pairs == 0) {
            ++r;
            int v = a[r];
            if ((long long)v * x <= MAXV) pairs += cnt2[v * x];
            if (v % x == 0) pairs += cnt2[v / x];
            ++cnt2[v];
        }
        bestR[l] = (pairs > 0) ? r : n + 1;
        int v = a[l];
        --cnt2[v];
        if ((long long)v * x <= MAXV) pairs -= cnt2[v * x];
        if (v % x == 0) pairs -= cnt2[v / x];
    }
}

static int quotGroupHead[MAXV + 1];
static int quotNext[MAXN];
static int qcnt[MAXV + 1];

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);
    for (int i = 0; i < m; ++i) {
        scanf("%d %d %d %d", &qs[i].opt, &qs[i].l, &qs[i].r, &qs[i].x);
        qs[i].id = i;
    }

    // Decide per x whether the offline two pointer table pays off: it costs
    // about 2*n moves, while answering online costs about qcnt[x]*MAXV/x.
    for (int i = 0; i < m; ++i) smallAns[i] = -1;
    for (int x = 0; x <= MAXV; ++x) quotGroupHead[x] = -1;
    for (int i = m - 1; i >= 0; --i) {
        if (qs[i].opt == 4 && qs[i].x > 1 && qs[i].x <= MAXV) {
            ++qcnt[qs[i].x];
            quotNext[i] = quotGroupHead[qs[i].x];
            quotGroupHead[qs[i].x] = i;
        }
    }
    for (int x = 2; x <= MAXV; ++x) {
        if (qcnt[x] == 0) continue;
        if ((long long)qcnt[x] * (MAXV / x) <= 2LL * n) continue;
        buildQuot(x);
        for (int i = quotGroupHead[x]; i >= 0; i = quotNext[i]) {
            smallAns[i] = (bestR[qs[i].l] <= qs[i].r) ? 1 : 0;
        }
    }

    // Mo's ordering
    int block = (int)(n / std::max(1.0, std::sqrt((double)m)));
    if (block < 1) block = 1;
    for (int i = 0; i < m; ++i) order[i] = i;
    std::sort(order, order + m, [&](int i, int j) {
        int bi = qs[i].l / block, bj = qs[j].l / block;
        if (bi != bj) return bi < bj;
        if (bi & 1) return qs[i].r > qs[j].r;
        return qs[i].r < qs[j].r;
    });

    memset(cnt, 0, sizeof(cnt));
    int L = 1, R = 0;
    for (int oi = 0; oi < m; ++oi) {
        int id = order[oi];
        int l = qs[id].l, r = qs[id].r;
        while (L > l) addVal(a[--L]);
        while (R < r) addVal(a[++R]);
        while (L < l) remVal(a[L++]);
        while (R > r) remVal(a[R--]);
        int res = 0;
        if (qs[id].opt == 1) {
            if (qs[id].x == 0) res = 1;
            else if (qs[id].x > MAXV) res = 0;
            else res = hasDiff(qs[id].x) ? 1 : 0;
        } else if (qs[id].opt == 2) {
            if (qs[id].x == 0) res = 0;
            else res = hasSum(qs[id].x) ? 1 : 0;
        } else if (qs[id].opt == 3) {
            if (qs[id].x == 0) res = 0;
            else res = hasProduct(qs[id].x) ? 1 : 0;
        } else {
            int x = qs[id].x;
            if (x == 0) res = 0;
            else if (x == 1) res = 1;
            else if (x > MAXV) res = 0;
            else if (smallAns[id] >= 0) {
                res = smallAns[id];
            } else {
                res = 0;
                for (int w = 1; (long long)w * x <= MAXV; ++w) {
                    if (cnt[w] > 0 && cnt[w * x] > 0) {
                        res = 1;
                        break;
                    }
                }
            }
        }
        ans[qs[id].id] = res;
    }
    for (int i = 0; i < m; ++i) puts(ans[i] ? "yuno" : "yumi");
    return 0;
}

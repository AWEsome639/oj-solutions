#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Point {
    int x, y;
};

struct Meta {
    unsigned int off;
    unsigned int d;   // length of lower chain
    unsigned int ui;  // length of upper chain interior (excluding both endpoints)
};

static inline bool lexLess(const Point &a, const Point &b) {
    if (a.x != b.x) return a.x < b.x;
    return a.y < b.y;
}
static inline bool lexEq(const Point &a, const Point &b) {
    return a.x == b.x && a.y == b.y;
}
static inline ll cross(const Point &a, const Point &b, const Point &c) {
    return (ll)(b.x - a.x) * (c.y - a.y) - (ll)(b.y - a.y) * (c.x - a.x);
}
static inline ll dot(const Point &p, ll a, ll b) {
    return a * p.x + b * p.y;
}

int N, M;
vector<Point> pool;
vector<Meta> meta;
vector<Point> allPts, lowChain, upChain;

void buildNode(int v) {
    int lc = v << 1, rc = v << 1 | 1;
    // Build up to 4 sorted runs: lower chain and upper interior of each child.
    int b[4], e[4];
    int nruns = 0;
    int kids[2] = {lc, rc};
    for (int t = 0; t < 2; ++t) {
        int c = kids[t];
        if (c >= M) {
            int idx = c - M;
            b[nruns] = idx;
            e[nruns] = idx + 1;
            ++nruns;
        } else {
            const Meta &mt = meta[c];
            b[nruns] = (int)mt.off;
            e[nruns] = (int)(mt.off + mt.d);
            ++nruns;
            if (mt.ui > 0) {
                b[nruns] = (int)(mt.off + mt.d);
                e[nruns] = (int)(mt.off + mt.d + mt.ui);
                ++nruns;
            }
        }
    }
    int cur[4];
    for (int i = 0; i < nruns; ++i) cur[i] = b[i];
    allPts.clear();
    while (true) {
        int best = -1;
        for (int i = 0; i < nruns; ++i) {
            if (cur[i] < e[i]) {
                if (best == -1 || lexLess(pool[cur[i]], pool[cur[best]])) best = i;
            }
        }
        if (best == -1) break;
        Point p = pool[cur[best]++];
        if (!allPts.empty() && lexEq(allPts.back(), p)) continue;
        allPts.push_back(p);
    }

    lowChain.clear();
    upChain.clear();
    size_t k = allPts.size();
    for (size_t i = 0; i < k; ++i) {
        const Point &p = allPts[i];
        while (lowChain.size() >= 2 && cross(lowChain[lowChain.size() - 2], lowChain.back(), p) <= 0)
            lowChain.pop_back();
        lowChain.push_back(p);
    }
    for (size_t i = 0; i < k; ++i) {
        const Point &p = allPts[i];
        while (upChain.size() >= 2 && cross(upChain[upChain.size() - 2], upChain.back(), p) >= 0)
            upChain.pop_back();
        upChain.push_back(p);
    }
    Meta mt;
    mt.off = (unsigned int)pool.size();
    mt.d = (unsigned int)lowChain.size();
    mt.ui = (upChain.size() >= 2) ? (unsigned int)(upChain.size() - 2) : 0u;
    pool.insert(pool.end(), lowChain.begin(), lowChain.end());
    if (mt.ui > 0) pool.insert(pool.end(), upChain.begin() + 1, upChain.end() - 1);
    meta[v] = mt;
}

static inline Point getUpPoint(const Meta &mt, unsigned int idx) {
    if (idx == 0) return pool[mt.off];
    if (idx == mt.ui + 1) return pool[mt.off + mt.d - 1];
    return pool[mt.off + mt.d + idx - 1];
}

ll queryNode(int v, ll a, ll b) {
    if (v >= M) {
        return dot(pool[v - M], a, b);
    }
    const Meta &mt = meta[v];
    if (b >= 0) {
        if (mt.d == 1) return dot(pool[mt.off], a, b);
        int len = (int)mt.ui + 2;
        int lo = 0, hi = len - 1;
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            ll v1 = dot(getUpPoint(mt, (unsigned int)mid), a, b);
            ll v2 = dot(getUpPoint(mt, (unsigned int)(mid + 1)), a, b);
            if (v1 < v2) lo = mid + 1;
            else hi = mid;
        }
        return dot(getUpPoint(mt, (unsigned int)lo), a, b);
    } else {
        int d = (int)mt.d;
        int lo = 0, hi = d - 1;
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            ll v1 = dot(pool[mt.off + mid], a, b);
            ll v2 = dot(pool[mt.off + mid + 1], a, b);
            if (v1 < v2) lo = mid + 1;
            else hi = mid;
        }
        return dot(pool[mt.off + lo], a, b);
    }
}

int main() {
    if (scanf("%d", &N) != 1) return 0;
    char type[4];
    scanf("%s", type);
    bool encoded = (type[0] != 'E');

    M = 1;
    int levels = 0;
    while (M < N) { M <<= 1; ++levels; }
    if (M < 2) M = 2; // ensure internal nodes exist

    pool.reserve((size_t)N * (levels + 2));
    pool.resize(N);
    meta.resize(M);
    allPts.reserve(N < (size_t)(M >> 1) ? N : (M >> 1));
    lowChain.reserve(N < (size_t)(M >> 1) ? N : (M >> 1));
    upChain.reserve(N < (size_t)(M >> 1) ? N : (M >> 1));

    ll last = 0;
    int cnt = 0;
    char cmd[4];
    for (int op = 0; op < N; ++op) {
        scanf("%s", cmd);
        if (cmd[0] == 'A') {
            ll x, y;
            scanf("%lld %lld", &x, &y);
            if (encoded) {
                ll mask = last & 0x7fffffffLL;
                x ^= mask;
                y ^= mask;
            }
            ++cnt;
            int p = cnt;
            Point pt;
            pt.x = (int)x;
            pt.y = (int)y;
            pool[p - 1] = pt;
            for (int k = 1; (p & ((1 << k) - 1)) == 0; ++k) {
                int v = (M + p - 1) >> k;
                buildNode(v);
            }
        } else {
            ll x, y, l, r;
            scanf("%lld %lld %lld %lld", &x, &y, &l, &r);
            if (encoded) {
                ll mask = last & 0x7fffffffLL;
                x ^= mask;
                y ^= mask;
                l ^= mask;
                r ^= mask;
            }
            int L = (int)l - 1 + M;
            int R = (int)r + M;
            ll ans = LLONG_MIN;
            while (L < R) {
                if (L & 1) {
                    ll q = queryNode(L, x, y);
                    if (q > ans) ans = q;
                    ++L;
                }
                if (R & 1) {
                    --R;
                    ll q = queryNode(R, x, y);
                    if (q > ans) ans = q;
                }
                L >>= 1;
                R >>= 1;
            }
            printf("%lld\n", ans);
            last = ans;
        }
    }
    return 0;
}

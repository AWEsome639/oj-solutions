#include <bits/stdc++.h>
using namespace std;

static const int MOD = 1000000007;
static const int MAXNODE = 12000005;
static int lc[MAXNODE], rc[MAXNODE];
static int s0[MAXNODE], s1[MAXNODE], s2[MAXNODE];
static int nodes = 0;

static const int BUFSIZE = 1 << 20;
static char ibuf[BUFSIZE];
static int ipos = 0, ilen = 0;

static long long readLong() {
    if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return 0; }
    char c;
    do {
        c = ibuf[ipos++];
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return 0; }
    } while (c <= ' ' && c != '-');
    int sign = 1;
    if (c == '-') { sign = -1; c = ibuf[ipos++]; }
    long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) break; }
        c = ibuf[ipos++];
    }
    return x * sign;
}

static int addmod(int a, int b) { int x = a + b; if (x >= MOD) x -= MOD; return x; }

static int updateOne(int prev, int l, int r, int pos, int w0, int w1, int w2) {
    int cur = ++nodes;
    lc[cur] = lc[prev]; rc[cur] = rc[prev];
    s0[cur] = addmod(s0[prev], w0);
    s1[cur] = addmod(s1[prev], w1);
    s2[cur] = addmod(s2[prev], w2);
    if (l == r) return cur;
    int mid = (l + r) >> 1;
    if (pos <= mid) lc[cur] = updateOne(lc[prev], l, mid, pos, w0, w1, w2);
    else rc[cur] = updateOne(rc[prev], mid + 1, r, pos, w0, w1, w2);
    return cur;
}

static int updateTwo(int prev, int l, int r, int p1, int w10, int w11, int w12,
                     int p2, int w20, int w21, int w22) {
    int cur = ++nodes;
    lc[cur] = lc[prev]; rc[cur] = rc[prev];
    int w0 = addmod(w10, w20);
    int w1 = addmod(w11, w21);
    int w2 = addmod(w12, w22);
    s0[cur] = addmod(s0[prev], w0);
    s1[cur] = addmod(s1[prev], w1);
    s2[cur] = addmod(s2[prev], w2);
    if (l == r) return cur;
    int mid = (l + r) >> 1;
    if (p2 <= mid) {
        lc[cur] = updateTwo(lc[prev], l, mid, p1, w10, w11, w12, p2, w20, w21, w22);
    } else if (p1 > mid) {
        rc[cur] = updateTwo(rc[prev], mid + 1, r, p1, w10, w11, w12, p2, w20, w21, w22);
    } else {
        lc[cur] = updateOne(lc[prev], l, mid, p1, w10, w11, w12);
        rc[cur] = updateOne(rc[prev], mid + 1, r, p2, w20, w21, w22);
    }
    return cur;
}

struct Sums { int a, b, c; };

static Sums queryPrefix(int root, int cnt, int U) {
    Sums res = {0, 0, 0};
    if (!root || cnt <= 0) return res;
    if (cnt >= U) { res.a = s0[root]; res.b = s1[root]; res.c = s2[root]; return res; }
    int u = root, l = 0, r = U - 1;
    while (u && l < r) {
        int mid = (l + r) >> 1;
        int leftSize = mid - l + 1;
        if (cnt <= leftSize) {
            u = lc[u]; r = mid;
        } else {
            int L = lc[u];
            if (L) { res.a += s0[L]; if (res.a >= MOD) res.a -= MOD; res.b += s1[L]; if (res.b >= MOD) res.b -= MOD; res.c += s2[L]; if (res.c >= MOD) res.c -= MOD; }
            cnt -= leftSize;
            u = rc[u]; l = mid + 1;
        }
    }
    if (u && cnt > 0) {
        res.a += s0[u]; if (res.a >= MOD) res.a -= MOD;
        res.b += s1[u]; if (res.b >= MOD) res.b -= MOD;
        res.c += s2[u]; if (res.c >= MOD) res.c -= MOD;
    }
    return res;
}

int main() {
    long long nll = readLong(), mll = readLong();
    if (nll <= 0) return 0;
    int n = (int)nll, m = (int)mll;
    vector<int> a(n + 1);
    vector<int> vals; vals.reserve(n);
    for (int i = 1; i <= n; i++) { a[i] = (int)readLong(); vals.push_back(a[i]); }
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int U = (int)vals.size();
    vector<int> roots(n + 1, 0);
    vector<int> pc1(n + 1, 0), pc2(n + 1, 0);
    int maxNodesEst = 1;
    for (int i = 1; i < n; i++) {
        long long u = a[i], v = a[i + 1];
        long long lo = min(u, v), hi = max(u, v);
        int sumuv = (int)((u + v) % MOD);
        int puv = (int)((u % MOD) * (v % MOD) % MOD);
        pc1[i] = addmod(pc1[i - 1], sumuv);
        pc2[i] = addmod(pc2[i - 1], puv);
        if (lo == hi) {
            roots[i] = roots[i - 1];
            continue;
        }
        int p1 = (int)(lower_bound(vals.begin(), vals.end(), (int)lo) - vals.begin());
        int p2 = (int)(lower_bound(vals.begin(), vals.end(), (int)hi) - vals.begin());
        int nw0 = MOD - 1;
        int nw1 = sumuv ? MOD - sumuv : 0;
        int nw2 = puv ? MOD - puv : 0;
        roots[i] = updateTwo(roots[i - 1], 0, U - 1, p1, 1, sumuv, puv, p2, nw0, nw1, nw2);
        maxNodesEst += 39;
    }
    pc1[n] = pc1[n - 1]; pc2[n] = pc2[n - 1];
    long long last = 0;
    string out; out.reserve((size_t)m * 12);
    char buf[32];
    for (int qi = 0; qi < m; qi++) {
        long long X = readLong(), L = readLong(), R = readLong();
        long long x = X ^ last;
        long long l = L ^ last;
        long long r = R ^ last;
        int le = (int)l;
        int re = (int)r - 1;
        int cnt = (re - le + 1) % MOD;
        int sum1 = pc1[re] - pc1[le - 1]; if (sum1 < 0) sum1 += MOD;
        int sum2 = pc2[re] - pc2[le - 1]; if (sum2 < 0) sum2 += MOD;
        int xi = (int)x;
        int cntBelow = (int)(lower_bound(vals.begin(), vals.end(), (int)x) - vals.begin());
        Sums A = queryPrefix(roots[re], cntBelow, U);
        Sums B = queryPrefix(roots[le - 1], cntBelow, U);
        int m0 = A.a - B.a; if (m0 < 0) m0 += MOD;
        int m1 = A.b - B.b; if (m1 < 0) m1 += MOD;
        int m2 = A.c - B.c; if (m2 < 0) m2 += MOD;
        int Acoef = (cnt - 2LL * m0) % MOD; if (Acoef < 0) Acoef += MOD;
        int Bcoef = (sum1 - 2LL * m1) % MOD; if (Bcoef < 0) Bcoef += MOD;
        int Ccoef = (sum2 - 2LL * m2) % MOD; if (Ccoef < 0) Ccoef += MOD;
        long long xm = xi % MOD;
        long long ans = ((long long)Acoef * xm % MOD * xm - (long long)Bcoef * xm + Ccoef) % MOD;
        if (ans < 0) ans += MOD;
        last = ans;
        int len = snprintf(buf, sizeof(buf), "%lld\n", ans);
        out.append(buf, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}

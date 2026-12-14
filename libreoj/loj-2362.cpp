#include <bits/stdc++.h>
using namespace std;

/* Earthworms: three monotone queues.
   q1 = untouched original worms (sorted descending), q2 = floor(p*x) pieces,
   q3 = the remaining pieces.  Every worm grows by q each second, so store
   "value - q*time" instead of the real length. */

static const int MAXN = 100005;
static int A[MAXN];

struct FastOut {
    static const int SZ = 1 << 22;
    char buf[SZ];
    int p;
    FastOut() : p(0) {}
    ~FastOut() { flush(); }
    void flush() { if (p) { fwrite(buf, 1, p, stdout); p = 0; } }
    inline void putc_(char c) { if (p == SZ) flush(); buf[p++] = c; }
    void putll(long long x) {
        if (x < 0) { putc_('-'); x = -x; }
        char t[24]; int n = 0;
        do { t[n++] = char('0' + x % 10); x /= 10; } while (x);
        while (n) putc_(t[--n]);
    }
};

static int q1[MAXN];
static int q2[7100005], q3[7100005];
static int h1, t1, h2, t2, h3, t3;

int main() {
    int n, m, q, u, v, t;
    if (scanf("%d %d %d %d %d %d", &n, &m, &q, &u, &v, &t) != 6) return 0;
    long long pnum = u, pden = v;
    for (int i = 0; i < n; ++i) scanf("%d", &A[i]);
    sort(A, A + n, greater<int>());
    h1 = t1 = 0;
    for (int i = 0; i < n; ++i) q1[t1++] = A[i];
    h2 = t2 = h3 = t3 = 0;
    FastOut out;
    /* cut lengths reported, one line */
    bool first = true;
    for (int sec = 1; sec <= m; ++sec) {
        /* pick the maximum real length */
        long long best = LLONG_MIN;
        int from = 0;
        if (h1 < t1) { long long cand = (long long)q1[h1] + (long long)q * (sec - 1); if (cand > best) { best = cand; from = 1; } }
        if (h2 < t2) { long long cand = (long long)q2[h2] + (long long)q * (sec - 1); if (cand > best) { best = cand; from = 2; } }
        if (h3 < t3) { long long cand = (long long)q3[h3] + (long long)q * (sec - 1); if (cand > best) { best = cand; from = 3; } }
        if (from == 1) ++h1; else if (from == 2) ++h2; else ++h3;
        long long x = best;
        long long l1 = x * pnum / pden;      /* floor(p*x) */
        long long l2 = x - l1;
        if (sec % t == 0) {
            if (!first) out.putc_(' ');
            out.putll(x);
            first = false;
        }
        q2[t2++] = (int)(l1 - (long long)q * sec);
        q3[t3++] = (int)(l2 - (long long)q * sec);
    }
    out.putc_('\n');
    /* final list: merge the three queues, largest first */
    int i1 = h1, i2 = h2, i3 = h3;
    long long total = (long long)(t1 - i1) + (t2 - i2) + (t3 - i3);
    first = true;
    for (long long cnt = 1; cnt <= total; ++cnt) {
        long long bv = LLONG_MIN;
        int f = 0;
        if (i1 < t1 && (long long)q1[i1] > bv) { bv = q1[i1]; f = 1; }
        if (i2 < t2 && (long long)q2[i2] > bv) { bv = q2[i2]; f = 2; }
        if (i3 < t3 && (long long)q3[i3] > bv) { bv = q3[i3]; f = 3; }
        if (f == 1) ++i1; else if (f == 2) ++i2; else ++i3;
        if (cnt % t == 0) {
            if (!first) out.putc_(' ');
            out.putll(bv + (long long)q * m);
            first = false;
        }
    }
    out.putc_('\n');
    out.flush();
    return 0;
}

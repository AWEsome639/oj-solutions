#include <bits/stdc++.h>
using namespace std;

static const int BUFSIZE = 1 << 20;
static char ibuf[BUFSIZE];
static int ipos = 0, ilen = 0;

static inline char gc() {
    if (ipos >= ilen) {
        ilen = (int)fread(ibuf, 1, BUFSIZE, stdin);
        ipos = 0;
        if (ilen <= 0) return 0;
    }
    return ibuf[ipos++];
}

static inline long long readLongLong() {
    char c;
    do { c = gc(); } while (c && c <= ' ');
    int neg = 0;
    if (c == '-') { neg = 1; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return neg ? -x : x;
}

static inline int readInt() {
    return (int)readLongLong();
}

struct OutBuf {
    static const int SZ = 1 << 20;
    char buf[SZ];
    int len;
    OutBuf() : len(0) {}
    ~OutBuf() { flush(); }
    inline void flush() {
        if (len) { fwrite(buf, 1, len, stdout); len = 0; }
    }
    inline void putChar(char c) {
        if (len == SZ) flush();
        buf[len++] = c;
    }
    inline void writeLongLong(long long x) {
        if (x == 0) { putChar('0'); return; }
        if (x < 0) { putChar('-'); x = -x; }
        char tmp[24];
        int p = 0;
        while (x > 0) { tmp[p++] = (char)('0' + (int)(x % 10)); x /= 10; }
        while (p > 0) putChar(tmp[--p]);
    }
} out;

// transition tables: state index = (a-1)*4 + b, a in 1..3, b in 0..3
static int transTbl[3][4][12];
static int coeffA[12], coeffB[12];

static void initTables() {
    for (int ta = 0; ta < 3; ++ta) {
        for (int tbc = 0; tbc < 4; ++tbc) {
            for (int s = 0; s < 12; ++s) {
                int a = s / 4 + 1;
                int b = s % 4;
                int na;
                if (ta == 0) na = a;
                else if (ta == 1) na = (a + b > 3 ? 3 : a + b);
                else na = 3;
                int nb;
                if (tbc == 0) nb = 0; // p == q+1 (no second element)
                else if (tbc == 1) nb = a; // L[p-1] == q
                else if (tbc == 2) nb = (a + b > 3 ? 3 : a + b); // == q-1
                else nb = 3; // <= q-2
                transTbl[ta][tbc][s] = (na - 1) * 4 + nb;
                coeffA[s] = (a == 2) ? 1 : 0;
                coeffB[s] = (a == 1 && b == 1) ? 1 : 0;
            }
        }
    }
}

int main() {
    freopen("migrate.in", "r", stdin);
    freopen("migrate.out", "w", stdout);
    initTables();
    int c = readInt(), t = readInt();
    (void)c;
    for (int tc = 0; tc < t; ++tc) {
        int n = readInt();
        long long d = readLongLong();
        vector<long long> x(n + 2);
        for (int i = 1; i <= n; ++i) x[i] = readLongLong();
        vector<int> R(n + 2, 0), L(n + 2, 0);
        int r = 0;
        for (int i = 1; i <= n; ++i) {
            if (r < i) r = i;
            while (r + 1 <= n && x[r + 1] - x[i] <= d) ++r;
            R[i] = r;
        }
        int l = 1;
        for (int j = 1; j <= n; ++j) {
            while (x[j] - x[l] > d) ++l;
            L[j] = l;
        }
        vector<int> cnt(n + 1, 0);
        for (int w = 1; w <= n; ++w) cnt[w] = R[w] - R[w - 1];

        vector<int> F((size_t)(n + 1) * 12, 0);
        for (int q = n; q >= 1; --q) {
            int p = R[q];
            if (p == q) continue;
            int ta;
            int lp = L[p];
            if (lp >= q) ta = 0;
            else if (lp == q - 1) ta = 1;
            else ta = 2;
            int tbc;
            if (p == q + 1) tbc = 0;
            else {
                int lpm = L[p - 1];
                if (lpm >= q) tbc = 1;
                else if (lpm == q - 1) tbc = 2;
                else tbc = 3;
            }
            int cq = cnt[q];
            int cqm1 = (q >= 2) ? cnt[q - 1] : 0;
            int *fq = &F[(size_t)q * 12];
            const int *fp = &F[(size_t)p * 12];
            const int *tr = transTbl[ta][tbc];
            for (int s = 0; s < 12; ++s) {
                fq[s] = coeffA[s] * cq + coeffB[s] * cqm1 + fp[tr[s]];
            }
        }
        long long ans = 0;
        for (int u = 1; u <= n; ++u) {
            int p = R[u];
            if (p > u) {
                int b0 = (p >= u + 2) ? 1 : 0;
                ans += F[(size_t)p * 12 + b0];
            }
        }
        out.writeLongLong(ans);
        out.putChar('\n');
    }
    out.flush();
    return 0;
}

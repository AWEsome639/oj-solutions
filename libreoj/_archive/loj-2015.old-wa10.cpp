// LOJ 2015 「SCOI2016」妖怪
// 妖怪在环境 (a,b) 下：max_atk = atk + (a/b)*dnf, max_dnf = dnf + (b/a)*atk
// strength_i(r) = atk+dnf + r*dnf + atk/r   (r = a/b > 0)
// 题目求 min_{r>0} max_i strength_i(r)，凸函数，三分（在 log r 上）。
#include <cstdio>
#include <cmath>
#include <cstdlib>
#include <cstring>

static char ibuf[1 << 22];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen <= 0) return -1; }
    return ibuf[ipos++];
}
static inline long long readLL() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

int n;
static double *AA, *DD, *aa;

static double evalS(double s) {
    double r = exp(s), inv = 1.0 / r;
    double best = -1e300;
    for (int i = 0; i < n; i++) {
        double v = AA[i] + DD[i] * r + aa[i] * inv;
        if (v > best) best = v;
    }
    return best;
}

int main() {
    n = (int)readLL();
    AA = (double *)malloc(sizeof(double) * n);
    DD = (double *)malloc(sizeof(double) * n);
    aa = (double *)malloc(sizeof(double) * n);
    for (int i = 0; i < n; i++) {
        long long atk = readLL(), dnf = readLL();
        AA[i] = (double)(atk + dnf);
        DD[i] = (double)dnf;
        aa[i] = (double)atk;
    }
    double lo = -10.0, hi = 10.0;   // log r ; r* in [sqrt(min a/d), sqrt(max a/d)] ⊂ [1e-4,1e4]
    for (int it = 0; it < 55; it++) {
        double m1 = lo + (hi - lo) / 3.0, m2 = hi - (hi - lo) / 3.0;
        if (evalS(m1) < evalS(m2)) hi = m2; else lo = m1;
    }
    double ans = evalS((lo + hi) * 0.5);
    printf("%.4f\n", ans);
    return 0;
}

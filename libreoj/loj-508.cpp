// LOJ 508 「LibreOJ NOI Round #1」失控的未来交通工具
// 带权并查集 + gcd。
// 结论：同一连通块内，u 到 v 的所有游走长度模 m 的集合 = dist(u,v) + H，
//   其中 H = <g>, g = gcd(m, 所有边的 2w, 所有环长)。环长在加边时用并查集势能算出。
//   于是可达余数恰为 { r : r ≡ dist(u,v) (mod G) }，G = g（g 初始化成 m，恒含 m 因子）。
// 询问即统计 i∈[0,c-1] 中满足 (x + i*b) ≡ d (mod G) 的个数，解一次线性同余 O(log m)。
#include <cstdio>
#include <cstdlib>
#include <algorithm>

static const int MAXN = 1000006;

static char ibuf[1 << 16];
static int ilen = 0, ipos = 0;
static inline int gc() {
    if (ipos == ilen) { ilen = (int)fread(ibuf, 1, 1 << 16, stdin); ipos = 0; if (ilen <= 0) return -1; }
    return ibuf[ipos++];
}
static inline long long readInt() {
    int c = gc();
    while (c != -1 && c <= ' ') c = gc();
    if (c == -1) return -1;
    long long x = 0;
    while (c > ' ') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

static int MOD;                       // 题目里的 m
static int par[MAXN], sz[MAXN], pot[MAXN], gg[MAXN];
static int stkNode[MAXN];

static long long gcdll(long long a, long long b) { while (b) { long long t = a % b; a = b; b = t; } return a; }

static int findroot(int x, int &dist) {
    int top = 0, cur = x;
    while (par[cur] != cur) { stkNode[top++] = cur; cur = par[cur]; }
    int root = cur;
    long long acc = 0;
    for (int i = top - 1; i >= 0; i--) {
        int node = stkNode[i];
        acc += pot[node];
        if (acc >= MOD) acc -= MOD;
        pot[node] = (int)acc;
        par[node] = root;
    }
    dist = (top ? pot[x] : 0);
    return root;
}

static long long exgcd(long long a, long long b, long long &x, long long &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    long long d = exgcd(b, a % b, y, x);
    y -= (a / b) * x;
    return d;
}

int main() {
    int n = (int)readInt();
    MOD = (int)readInt();
    int q = (int)readInt();
    if (n < 0) return 0;
    for (int i = 1; i <= n; i++) {
        par[i] = i; sz[i] = 1; pot[i] = 0; gg[i] = MOD;
    }
    static char obuf[1 << 16];
    int olen = 0;
    for (int qi = 0; qi < q; qi++) {
        int op = (int)readInt();
        if (op == 1) {
            int u = (int)readInt(), v = (int)readInt();
            long long w = readInt();
            int du, dv;
            int ru = findroot(u, du), rv = findroot(v, dv);
            long long tw = (2 * w) % MOD;
            if (ru == rv) {
                long long cyc = ((long long)du + dv + w) % MOD;
                gg[ru] = (int)gcdll(gcdll(gg[ru], cyc), tw);
            } else {
                long long ng = gcdll(gcdll(gg[ru], gg[rv]), tw);
                // dist(ru, rv) = off，使得 dist(u, rv) = w + dist(v, rv)
                long long off = ((w + dv - du) % MOD + MOD) % MOD;
                if (sz[ru] < sz[rv]) {
                    par[ru] = rv; pot[ru] = (int)off; sz[rv] += sz[ru]; gg[rv] = (int)ng;
                } else {
                    par[rv] = ru; pot[rv] = (int)((MOD - off) % MOD); sz[ru] += sz[rv]; gg[ru] = (int)ng;
                }
            }
        } else {
            int u = (int)readInt(), v = (int)readInt();
            long long x = readInt(), b = readInt(), c = readInt();
            int du, dv;
            int ru = findroot(u, du), rv = findroot(v, dv);
            long long cnt = 0;
            if (ru == rv) {
                long long G = gg[ru];
                long long d = ((long long)du + dv) % MOD;
                if (G <= 1) {
                    cnt = c;
                } else {
                    long long a = b % G;
                    long long t = ((d - x) % G + G) % G;
                    long long g2 = gcdll(a, G);
                    if (t % g2 != 0) {
                        cnt = 0;
                    } else {
                        long long aa = a / g2, GG = G / g2, tt = t / g2;
                        long long inv, tmp;
                        if (GG == 1) { inv = 0; }
                        else { exgcd(aa, GG, inv, tmp); inv = ((inv % GG) + GG) % GG; }
                        long long i0 = (__int128)tt * inv % GG;
                        if (i0 <= c - 1) cnt = (c - 1 - i0) / GG + 1;
                        else cnt = 0;
                    }
                }
            } else {
                cnt = 0;
            }
            // 输出
            char tmpb[24];
            int tl = 0;
            if (cnt == 0) tmpb[tl++] = '0';
            while (cnt > 0) { tmpb[tl++] = (char)('0' + cnt % 10); cnt /= 10; }
            while (tl > 0) {
                if (olen == (int)sizeof(obuf)) { fwrite(obuf, 1, olen, stdout); olen = 0; }
                obuf[olen++] = tmpb[--tl];
            }
            if (olen == (int)sizeof(obuf)) { fwrite(obuf, 1, olen, stdout); olen = 0; }
            obuf[olen++] = '\n';
        }
    }
    if (olen) fwrite(obuf, 1, olen, stdout);
    return 0;
}

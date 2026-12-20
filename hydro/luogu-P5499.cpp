#include <bits/stdc++.h>
using namespace std;

static const int MOD = 99991;
static const int MAXN = 1000005;

static int par[MAXN];        // father of each node
static int fchild[MAXN];     // first child in linked list
static int nxt[MAXN];        // next sibling
static int sz[MAXN];         // subtree size
static int heavy[MAXN];      // heavy child
static int chainTop[MAXN];   // head of the chain containing the node
static int val[MAXN];        // current weight, -1 means undefined (ignored node)
static int sumCh[MAXN];      // sum over its charge set
static int prodCh[MAXN];     // product over its charge set
static int chainSum[MAXN];   // sum of weights on the chain headed by this node
static int chainProd[MAXN];  // product of weights on that chain
static unsigned char opSym[MAXN];  // 0 = '+', 1 = '*'
static int order_[MAXN];     // bfs order
static int invv[MOD + 1];    // modular inverses

static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;

static inline int readInt() {
    int c;
    for (;;) {
        if (ipos >= ilen) {
            ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
            ipos = 0;
            if (ilen <= 0) return -1;
        }
        c = (unsigned char)ibuf[ipos];
        if (c > ' ') break;
        ++ipos;
    }
    int x = 0;
    for (;;) {
        if (ipos >= ilen) {
            ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
            ipos = 0;
            if (ilen <= 0) break;
        }
        c = (unsigned char)ibuf[ipos];
        if (c < '0' || c > '9') { ++ipos; break; }
        x = x * 10 + (c - '0');
        ++ipos;
    }
    return x;
}

static char obuf[1 << 20];
static int opos = 0;

static inline void flushOut() {
    if (opos) { fwrite(obuf, 1, opos, stdout); opos = 0; }
}
static inline void putChar(char c) {
    if (opos == (int)sizeof(obuf)) flushOut();
    obuf[opos++] = c;
}
static inline void putInt(int x) {
    char tmp[12];
    int len = 0;
    if (x == 0) tmp[len++] = '0';
    while (x > 0) { tmp[len++] = (char)('0' + x % 10); x /= 10; }
    while (len > 0) {
        if (opos == (int)sizeof(obuf)) flushOut();
        obuf[opos++] = tmp[--len];
    }
}

// Change the weight of node cur to nv and push the change up along light edges.
static inline void propagate(int cur, int nv) {
    for (;;) {
        int old = val[cur];
        if (old == nv) return;
        int h = chainTop[cur];
        int t = chainSum[h] + nv - old;
        t %= MOD;
        if (t < 0) t += MOD;
        chainSum[h] = t;
        chainProd[h] = (int)((long long)chainProd[h] * invv[old] % MOD * nv % MOD);
        val[cur] = nv;
        int p = par[h];
        if (!p) return;
        // the chain of h is one of the chains inside the charge set of p
        int s2 = sumCh[p] + nv - old;
        s2 %= MOD;
        if (s2 < 0) s2 += MOD;
        sumCh[p] = s2;
        prodCh[p] = (int)((long long)prodCh[p] * invv[old] % MOD * nv % MOD);
        cur = p;
        nv = opSym[p] ? prodCh[p] : sumCh[p];
    }
}

int main() {
    int n = readInt();
    int m = readInt();
    if (n <= 0) return 0;

    for (int i = 2; i <= n; ++i) {
        int p = readInt();
        par[i] = p;
        nxt[i] = fchild[p];
        fchild[p] = i;
    }

    for (int i = 1; i <= n; ++i) {
        int v = readInt();
        if (fchild[i] == 0) {
            val[i] = v % MOD;
            opSym[i] = 0;
        } else {
            opSym[i] = (unsigned char)(v & 1);
            val[i] = 0;
        }
    }

    // breadth first order, so every father comes before his children
    order_[0] = 1;
    int qt = 1;
    for (int qi = 0; qi < qt; ++qi) {
        int u = order_[qi];
        for (int c = fchild[u]; c; c = nxt[c]) order_[qt++] = c;
    }

    for (int i = 1; i <= n; ++i) sz[i] = 1;
    for (int i = n - 1; i >= 1; --i) {
        int u = order_[i];
        sz[par[u]] += sz[u];
    }

    // heavy child: biggest subtree, ties broken by the smaller index
    for (int u = 1; u <= n; ++u) {
        int best = 0, hc = 0;
        for (int c = fchild[u]; c; c = nxt[c]) {
            if (sz[c] > best || (sz[c] == best && c < hc)) { best = sz[c]; hc = c; }
        }
        heavy[u] = hc;
    }

    chainTop[1] = 1;
    for (int i = 0; i < n; ++i) {
        int u = order_[i];
        int hv = heavy[u];
        for (int c = fchild[u]; c; c = nxt[c]) chainTop[c] = (c == hv) ? chainTop[u] : c;
    }

    for (int i = 1; i <= n; ++i) {
        chainSum[i] = 0;
        chainProd[i] = 1;
        sumCh[i] = 0;
        prodCh[i] = 1;
    }

    // bottom up: deeper nodes are handled first, so every chain of a light
    // child is already complete when its father is evaluated
    for (int i = n - 1; i >= 0; --i) {
        int u = order_[i];
        if (fchild[u] == 0) {
            // leaf, value already read
        } else {
            int hv = heavy[u];
            int s = 0, p = 1, has = 0;
            for (int c = fchild[u]; c; c = nxt[c]) {
                if (c == hv) continue;
                s += chainSum[c];
                if (s >= MOD) s -= MOD;
                p = (int)((long long)p * chainProd[c] % MOD);
                has = 1;
            }
            if (has) {
                sumCh[u] = s;
                prodCh[u] = p;
                val[u] = opSym[u] ? p : s;
            } else {
                sumCh[u] = 0;
                prodCh[u] = 1;
                val[u] = -1;  // no light child: this node is ignored
            }
        }
        if (val[u] >= 0) {
            int h = chainTop[u];
            int t = chainSum[h] + val[u];
            if (t >= MOD) t -= MOD;
            chainSum[h] = t;
            chainProd[h] = (int)((long long)chainProd[h] * val[u] % MOD);
        }
    }

    // modular inverses of 1 .. MOD-1 (MOD is prime)
    invv[1] = 1;
    for (int i = 2; i < MOD; ++i)
        invv[i] = (int)((long long)(MOD - MOD / i) * invv[MOD % i] % MOD);

    for (int qi = 0; qi < m; ++qi) {
        int c = readInt();
        int k = readInt();
        if (c <= 0 || k <= 0) break;
        if (c == 1) {
            int nv = readInt() % MOD;
            propagate(k, nv);
        } else if (c == 2) {
            opSym[k] ^= 1;
            if (val[k] >= 0) {
                int nv = opSym[k] ? prodCh[k] : sumCh[k];
                propagate(k, nv);
            }
        } else {
            int h = chainTop[k];
            putInt(chainSum[h]);
            putChar(' ');
            putInt(chainProd[h]);
            putChar('\n');
        }
    }
    flushOut();
    return 0;
}

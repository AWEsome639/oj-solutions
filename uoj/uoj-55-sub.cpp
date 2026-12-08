// UOJ #55 【WC2014】紫荆花之恋
#include <functional>
#include <string>
#include <map>
#include <set>
#include <queue>
#include <deque>
#include <numeric>
#include <cstdint>
#include <tuple>
#include <array>
#include <climits>
#include <cmath>
#include <utility>
#include <iostream>
#include <limits>
// online growing tree; count pairs (i,j) with dist(i,j) <= r_i + r_j after each insertion
// dynamic centroid decomposition (scapegoat rebuild) + treap of (r_v - dist(v,x)) per centroid
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <vector>
#include <algorithm>
using namespace std;

static const int MAXN = 100005;
static const int MAXT = 6200000;
static const int LOG = 18;

static int n;
static int head[MAXN], nxt_[MAXN * 2], too[MAXN * 2], wtt[MAXN * 2], ecnt = 0;
static int depv[MAXN], cwv[MAXN];
static long long dR[MAXN];
static int upv[LOG][MAXN];
static int rvv[MAXN];

static inline void addEdge(int u, int v, int w) {
    too[ecnt] = v; wtt[ecnt] = w; nxt_[ecnt] = head[u]; head[u] = ecnt++;
}
static inline int lcaOf(int u, int v) {
    if (depv[u] < depv[v]) { int t = u; u = v; v = t; }
    int d = depv[u] - depv[v];
    for (int k = 0; k < LOG; k++) if ((d >> k) & 1) u = upv[k][u];
    if (u == v) return u;
    for (int k = LOG - 1; k >= 0; k--) if (upv[k][u] != upv[k][v]) { u = upv[k][u]; v = upv[k][v]; }
    return upv[0][u];
}
static inline long long distUV(int u, int v) {
    int w = lcaOf(u, v);
    return dR[u] + dR[v] - 2 * dR[w];
}

/* ---------------- treap (multiset, count of keys >= th) ---------------- */
static int tlc[MAXT], trc[MAXT], tsz[MAXT], tkey[MAXT];
static int tcnt = 0, ftop = 0;
static int fstk[MAXT];

static inline unsigned prand(int i) {
    unsigned h = (unsigned)i * 2654435761u;
    h ^= h >> 15; h *= 0x2c1b3c6du; h ^= h >> 12; h *= 0x9e3779b1u; h ^= h >> 16;
    return h;
}
static inline int newNode(int k) {
    int id;
    if (ftop) id = fstk[--ftop];
    else { id = ++tcnt; if (id >= MAXT) abort(); }
    tkey[id] = k; tlc[id] = trc[id] = 0; tsz[id] = 1;
    return id;
}
static void freeNodeRec(int r) {
    if (!r) return;
    fstk[ftop++] = r;
    freeNodeRec(tlc[r]);
    freeNodeRec(trc[r]);
}
static inline void pull(int x) { tsz[x] = 1 + tsz[tlc[x]] + tsz[trc[x]]; }
static int ins(int t, int nd) {
    if (!t) return nd;
    if (tkey[nd] < tkey[t]) {
        tlc[t] = ins(tlc[t], nd);
        if (prand(tlc[t]) > prand(t)) { int y = tlc[t]; tlc[t] = trc[y]; trc[y] = t; pull(t); pull(y); return y; }
        pull(t); return t;
    } else {
        trc[t] = ins(trc[t], nd);
        if (prand(trc[t]) > prand(t)) { int y = trc[t]; trc[t] = tlc[y]; tlc[y] = t; pull(t); pull(y); return y; }
        pull(t); return t;
    }
}
static inline long long cntGE(int t, int th) {
    long long r = 0;
    while (t) {
        if (tkey[t] >= th) { r += 1 + tsz[trc[t]]; t = tlc[t]; }
        else t = trc[t];
    }
    return r;
}

/* ---------------- centroid tree ---------------- */
static int ctPar[MAXN], rsz[MAXN];
static vector<int> ctCh[MAXN];
static int tT[MAXN], tS[MAXN];
static int rootCt = 0;

/* rebuild scratch */
static int markv[MAXN], mstamp = 0;
static int remv[MAXN], rstamp = 0;
static int csm[MAXN], cstam = 0;
static int pvv[MAXN], subv[MAXN];
static int ordv[MAXN], dfsstk[MAXN], dfspr[MAXN];
static long long dfsd[MAXN];
static int jobS[MAXN * 2], jobPt[MAXN * 2];
static vector<int> regbuf;

static void rebuild(int rt) {
    int P = ctPar[rt];
    ++mstamp;
    int tp = 0; dfsstk[tp++] = rt; markv[rt] = mstamp;
    regbuf.clear();
    while (tp) {
        int x = dfsstk[--tp];
        regbuf.push_back(x);
        for (size_t i = 0; i < ctCh[x].size(); i++) { int y = ctCh[x][i]; markv[y] = mstamp; dfsstk[tp++] = y; }
    }
    for (size_t i = 0; i < regbuf.size(); i++) {
        int v = regbuf[i];
        freeNodeRec(tT[v]); tT[v] = 0;
        freeNodeRec(tS[v]); tS[v] = 0;
        ctCh[v].clear();
    }
    if (P) {
        vector<int> &cv = ctCh[P];
        for (size_t i = 0; i < cv.size(); i++) if (cv[i] == rt) { cv[i] = cv.back(); cv.pop_back(); break; }
    }
    ++rstamp;
    int jt = 0;
    jobS[jt] = rt; jobPt[jt] = P; jt = 1;
    while (jt) {
        --jt;
        int start = jobS[jt], ctP = jobPt[jt];
        ++cstam; int cs = cstam;
        int ds = 0; dfsstk[ds++] = start; csm[start] = cs; pvv[start] = 0;
        int on = 0;
        while (ds) {
            int x = dfsstk[--ds]; ordv[on++] = x;
            for (int e = head[x]; e != -1; e = nxt_[e]) {
                int y = too[e];
                if (markv[y] == mstamp && remv[y] != rstamp && csm[y] != cs) { csm[y] = cs; pvv[y] = x; dfsstk[ds++] = y; }
            }
        }
        int total = on;
        for (int i = 0; i < on; i++) subv[ordv[i]] = 1;
        for (int i = on - 1; i > 0; i--) { int x = ordv[i]; subv[pvv[x]] += subv[x]; }
        int c = start;
        for (;;) {
            int mv = 0;
            for (int e = head[c]; e != -1; e = nxt_[e]) {
                int y = too[e];
                if (markv[y] != mstamp || remv[y] == rstamp || csm[y] != cs) continue;
                int part = (pvv[y] == c) ? subv[y] : total - subv[c];
                if (part * 2 > total) { mv = y; break; }
            }
            if (!mv) break;
            c = mv;
        }
        remv[c] = rstamp;
        rsz[c] = total; ctPar[c] = ctP;
        if (ctP) ctCh[ctP].push_back(c); else rootCt = c;
        tT[c] = ins(tT[c], newNode(rvv[c]));
        {   /* dist from c */
            int s2 = 0; dfsstk[s2] = c; dfspr[s2] = 0; dfsd[s2] = 0; s2++;
            while (s2) {
                --s2; int x = dfsstk[s2], px = dfspr[s2]; long long d = dfsd[s2];
                if (x != c) tT[c] = ins(tT[c], newNode(rvv[x] - (int)d));
                for (int e = head[x]; e != -1; e = nxt_[e]) {
                    int y = too[e];
                    if (y == px || markv[y] != mstamp || remv[y] == rstamp || csm[y] != cs) continue;
                    dfsstk[s2] = y; dfspr[s2] = x; dfsd[s2] = d + wtt[e]; s2++;
                }
            }
        }
        if (ctP) {  /* S keys are distances to ctP */
            int entry = 0, ew = 0;
            for (int e = head[ctP]; e != -1; e = nxt_[e]) { int y = too[e]; if (markv[y] == mstamp && csm[y] == cs && remv[y] != rstamp) { entry = y; ew = wtt[e]; break; } }
            if (entry) {
                int s2 = 0; dfsstk[s2] = entry; dfspr[s2] = 0; dfsd[s2] = ew; s2++;
                while (s2) {
                    --s2; int x = dfsstk[s2], px = dfspr[s2]; long long d = dfsd[s2];
                    tS[c] = ins(tS[c], newNode(rvv[x] - (int)d));
                    for (int e = head[x]; e != -1; e = nxt_[e]) {
                        int y = too[e];
                        if (y == px || markv[y] != mstamp || remv[y] == rstamp || csm[y] != cs) continue;
                        dfsstk[s2] = y; dfspr[s2] = x; dfsd[s2] = d + wtt[e]; s2++;
                    }
                }
            }
        }
        for (int e = head[c]; e != -1; e = nxt_[e]) {
            int y = too[e];
            if (markv[y] == mstamp && remv[y] != rstamp && csm[y] == cs) { jobS[jt] = y; jobPt[jt] = c; jt++; }
        }
    }
}

/* ---------------- fast input ---------------- */
static char ibuf[1 << 22];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen <= 0) return -1; }
    return ibuf[ipos++];
}
static inline bool readInt(long long &out) {
    int c = gc();
    while (c <= ' ') { if (c < 0) return false; c = gc(); }
    long long s = 0;
    while (c > ' ') { s = s * 10 + (c - '0'); c = gc(); }
    out = s; return true;
}

static int pathv[MAXN];
static long long pdu[MAXN];

int main() {
    memset(head, -1, sizeof(head));
    long long dummy;
    readInt(dummy);          /* test id */
    readInt(dummy); n = (int)dummy;
    if (n <= 0) return 0;
    long long a, c, r;
    readInt(a); readInt(c); readInt(r);
    rvv[1] = (int)r; cwv[1] = 0;
    depv[1] = 1; dR[1] = 0;
    for (int k = 0; k < LOG; k++) upv[k][1] = 0;
    upv[0][1] = 0;
    ctPar[1] = 0; rsz[1] = 1; rootCt = 1;
    tT[1] = ins(0, newNode(rvv[1]));
    tS[1] = 0;
    long long last = 0;
    fputs("0\n", stdout);
    for (int u = 2; u <= n; u++) {
        readInt(a); readInt(c); readInt(r);
        unsigned int pa = (unsigned int)a ^ (unsigned int)(last % 1000000000LL);
        int p = (int)pa;
        rvv[u] = (int)r; cwv[u] = (int)c; depv[u] = depv[p] + 1; dR[u] = dR[p] + c;
        addEdge(u, p, (int)c); addEdge(p, u, (int)c);
        upv[0][u] = p;
        for (int k = 1; k < LOG; k++) upv[k][u] = upv[k - 1][upv[k - 1][u]];
        /* path from p up in centroid tree */
        int k = 0;
        int x = p;
        while (x) { pathv[k] = x; pdu[k] = c + (x == p ? 0 : distUV(p, x)); k++; x = ctPar[x]; }
        /* query */
        long long add = 0;
        for (int i = 0; i < k; i++) {
            long long th = pdu[i] - r;
            add += cntGE(tT[pathv[i]], (int)th);
            if (i > 0) add -= cntGE(tS[pathv[i - 1]], (int)th);
        }
        last += add;
        /* output */
        {
            char buf[24]; int bl = 0; long long v = last;
            if (!v) buf[bl++] = '0';
            while (v > 0) { buf[bl++] = char('0' + v % 10); v /= 10; }
            for (int i = 0; i < bl / 2; i++) { char t = buf[i]; buf[i] = buf[bl - 1 - i]; buf[bl - 1 - i] = t; }
            buf[bl++] = '\n';
            fwrite(buf, 1, bl, stdout);
        }
        /* insert */
        ctPar[u] = p; ctCh[p].push_back(u); rsz[u] = 1;
        tT[u] = ins(0, newNode(rvv[u]));
        tS[u] = ins(0, newNode(rvv[u] - (int)c));
        for (int i = 0; i < k; i++) {
            int xi = pathv[i];
            rsz[xi]++;
            tT[xi] = ins(tT[xi], newNode(rvv[u] - (int)pdu[i]));
            if (i > 0) tS[pathv[i - 1]] = ins(tS[pathv[i - 1]], newNode(rvv[u] - (int)pdu[i]));
        }
        /* rebalance: first violation from leaf upward */
        int cy = u, cx = p;
        while (cx) {
            if ((long long)rsz[cy] * 4 > (long long)rsz[cx] * 3) { rebuild(cx); break; }
            cy = cx; cx = ctPar[cx];
        }
    }
    return 0;
}

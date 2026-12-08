// UOJ #55 【WC2014】紫荆花之恋
// online growing tree; count pairs (i,j) with dist(i,j) <= r_i + r_j after each insertion
// dynamic centroid decomposition (scapegoat rebuild) + treap of (r_v - dist(v,x)) per centroid
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <vector>
#include <algorithm>
using namespace std;

static const int MAXN = 100005;
static const int MAXT = 8000000;      /* 2*n*DEPTH_CAP max live nodes */
static const int DEPTH_CAP = 36;      /* hard centroid-depth bound -> treap pool bound */

static int n;
static int head[MAXN], nxt_[MAXN * 2], too[MAXN * 2], wtt[MAXN * 2], ecnt = 0;
static int rvv[MAXN];
static vector<pair<int,int> > ancD[MAXN];   /* (centroid ancestor, dist) ordered from root downward */

static inline void addEdge(int u, int v, int w) {
    too[ecnt] = v; wtt[ecnt] = w; nxt_[ecnt] = head[u]; head[u] = ecnt++;
}
/* ---------------- treap (multiset, count of keys >= th) ---------------- */
static int tlc[MAXT], trc[MAXT], tsz[MAXT], tkey[MAXT];
static int tcnt = 0, freeHead = 0;

static inline unsigned prand(int i) {
    unsigned h = (unsigned)i * 2654435761u;
    h ^= h >> 15; h *= 0x2c1b3c6du; h ^= h >> 12; h *= 0x9e3779b1u; h ^= h >> 16;
    return h;
}
static inline int newNode(int k) {
    int id;
    if (freeHead) { id = freeHead; freeHead = tlc[id]; }
    else { id = ++tcnt; if (id >= MAXT) abort(); }
    tkey[id] = k; tlc[id] = trc[id] = 0; tsz[id] = 1;
    return id;
}
static void freeNodeRec(int r) {          /* recycle: free list threaded through tlc */
    if (!r) return;
    int a = tlc[r], b = trc[r];
    tlc[r] = freeHead; freeHead = r;
    freeNodeRec(a);
    freeNodeRec(b);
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
    int pre = (int)ancD[rt].size() - 1;   /* ancestors strictly above the region: keep them */
    for (size_t i = 0; i < regbuf.size(); i++) {
        int v = regbuf[i];
        freeNodeRec(tT[v]); tT[v] = 0;
        freeNodeRec(tS[v]); tS[v] = 0;
        ctCh[v].clear();
        ancD[v].resize(pre);
        ancD[v].reserve(pre + 40);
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
        ancD[c].push_back(make_pair(c, 0));
        {   /* dist from c */
            int s2 = 0; dfsstk[s2] = c; dfspr[s2] = 0; dfsd[s2] = 0; s2++;
            while (s2) {
                --s2; int x = dfsstk[s2], px = dfspr[s2]; long long d = dfsd[s2];
                if (x != c) { tT[c] = ins(tT[c], newNode(rvv[x] - (int)d)); ancD[x].push_back(make_pair(c, (int)d)); }
                for (int e = head[x]; e != -1; e = nxt_[e]) {
                    int y = too[e];
                    if (y == px || csm[y] != cs) continue;  /* traverse whole component, may cross the centroid */
                    dfsstk[s2] = y; dfspr[s2] = x; dfsd[s2] = d + wtt[e]; s2++;
                }
            }
        }
        if (ctP) {  /* S keys are distances to ctP */
            int entry = 0, ew = 0;
            for (int e = head[ctP]; e != -1; e = nxt_[e]) { int y = too[e]; if (markv[y] == mstamp && csm[y] == cs) { entry = y; ew = wtt[e]; break; }  /* entry may be the centroid c itself */ }
            if (entry) {
                int s2 = 0; dfsstk[s2] = entry; dfspr[s2] = 0; dfsd[s2] = ew; s2++;
                while (s2) {
                    --s2; int x = dfsstk[s2], px = dfspr[s2]; long long d = dfsd[s2];
                    tS[c] = ins(tS[c], newNode(rvv[x] - (int)d));
                    for (int e = head[x]; e != -1; e = nxt_[e]) {
                        int y = too[e];
                        if (y == px || csm[y] != cs) continue;  /* traverse whole component, may cross the centroid */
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

int main() {
    memset(head, -1, sizeof(head));
    long long dummy;
    readInt(dummy);          /* test id */
    readInt(dummy); n = (int)dummy;
    if (n <= 0) return 0;
    long long a, c, r;
    readInt(a); readInt(c); readInt(r);
    rvv[1] = (int)r;
    ancD[1].push_back(make_pair(1, 0));
    ctPar[1] = 0; rsz[1] = 1; rootCt = 1;
    tT[1] = ins(0, newNode(rvv[1]));
    tS[1] = 0;
    long long last = 0;
    fputs("0\n", stdout);
    for (int u = 2; u <= n; u++) {
        readInt(a); readInt(c); readInt(r);
        unsigned int pa = (unsigned int)a ^ (unsigned int)(last % 1000000000LL);
        int p = (int)pa;
        rvv[u] = (int)r;
        addEdge(u, p, (int)c); addEdge(p, u, (int)c);
        const vector<pair<int,int> > &AP = ancD[p];
        int ka = (int)AP.size();
        /* query: walk p's centroid ancestors from the deepest upward */
        long long add = 0;
        for (int i = ka - 1; i >= 0; i--) {
            long long th = (long long)c + AP[i].second - r;
            add += cntGE(tT[AP[i].first], (int)th);
            if (i < ka - 1) add -= cntGE(tS[AP[i + 1].first], (int)th);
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
        ancD[u].clear(); ancD[u].reserve(ka + 1);
        for (int i = 0; i < ka; i++) ancD[u].push_back(make_pair(AP[i].first, AP[i].second + (int)c));
        ancD[u].push_back(make_pair(u, 0));
        tT[u] = ins(0, newNode(rvv[u]));
        tS[u] = ins(0, newNode(rvv[u] - (int)c));
        for (int i = ka - 1; i >= 0; i--) {
            long long du = (long long)c + AP[i].second;
            int xi = AP[i].first;
            rsz[xi]++;
            tT[xi] = ins(tT[xi], newNode(rvv[u] - (int)du));
            if (i < ka - 1) tS[AP[i + 1].first] = ins(tS[AP[i + 1].first], newNode(rvv[u] - (int)du));
        }
        /* rebalance: first weight violation from the leaf upward */
        int cy = u, cx = p;
        while (cx) {
            if ((long long)rsz[cy] * 5 > (long long)rsz[cx] * 4) { rebuild(cx); break; }
            cy = cx; cx = ctPar[cx];
        }
        /* hard safety cap on centroid-tree depth (bounds the treap pool) */
        if ((int)ancD[u].size() > DEPTH_CAP) rebuild(ancD[u][DEPTH_CAP / 2].first);
    }
    return 0;
}

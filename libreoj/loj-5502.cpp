#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 50005;
static const int MAXM = 200005;
static const int HT_BITS = 20;
static const int HT_SIZE = 1 << HT_BITS;
static const int HT_MASK = HT_SIZE - 1;

static int eu[MAXM], ev[MAXM];
static long long ekey[MAXM];
static int ht[HT_SIZE];
static int succE[MAXM], predE[MAXM];
static unsigned char reqE[MAXM];
static int indeg[MAXN], outdeg[MAXN];
static int headOut[MAXN], nxtOut[MAXM];
static int destOff[MAXM], destLen[MAXM], supStart[MAXM];
static int chainDest[MAXM];
static int stackV[MAXM], stackE[MAXM], tourE[MAXM];
static char ibuf[1 << 20];
static size_t ipos = 0, ilen = 0;

static inline int readInt() {
    char c;
    for (;;) {
        if (ipos == ilen) {
            ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
            ipos = 0;
            if (!ilen) return -1;
        }
        c = ibuf[ipos++];
        if (c >= '0' && c <= '9') break;
    }
    int x = c - '0';
    for (;;) {
        if (ipos == ilen) {
            ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
            ipos = 0;
            if (!ilen) break;
        }
        c = ibuf[ipos++];
        if (c < '0' || c > '9') break;
        x = x * 10 + (c - '0');
    }
    return x;
}

static inline int findEdge(long long key) {
    unsigned long long h = (unsigned long long)key * 11995408973635179863ULL;
    int idx = (int)(h >> (64 - HT_BITS));
    while (ht[idx]) {
        int e = ht[idx] - 1;
        if (ekey[e] == key) return e;
        idx = (idx + 1) & HT_MASK;
    }
    return -1;
}

int main() {
    int n = readInt(), m = readInt();
    for (int i = 0; i < m; ++i) {
        int a = readInt(), b = readInt();
        eu[i] = a; ev[i] = b;
        long long key = (long long)a * (n + 1) + b;
        ekey[i] = key;
        outdeg[a]++; indeg[b]++;
        unsigned long long h = (unsigned long long)key * 11995408973635179863ULL;
        int idx = (int)(h >> (64 - HT_BITS));
        while (ht[idx]) idx = (idx + 1) & HT_MASK;
        ht[idx] = i + 1;
    }
    int t = readInt();
    int reqCnt = 0;
    bool ok = true;
    for (int s = 0; s < t && ok; ++s) {
        int k = readInt();
        int prev = readInt();
        int prevEdge = -1;
        for (int j = 1; j < k; ++j) {
            int cur = readInt();
            if (ok) {
                long long key = (long long)prev * (n + 1) + cur;
                int e = findEdge(key);
                if (e < 0) { ok = false; }
                else {
                    if (!reqE[e]) { reqE[e] = 1; ++reqCnt; }
                    if (prevEdge != -1) {
                        if (succE[prevEdge] && succE[prevEdge] != e + 1) ok = false;
                        if (predE[e] && predE[e] != prevEdge + 1) ok = false;
                        if (ok) { succE[prevEdge] = e + 1; predE[e] = prevEdge + 1; }
                    }
                }
                prevEdge = e;
            }
            prev = cur;
        }
    }
    if (ok) {
        for (int v = 1; v <= n; ++v) if (indeg[v] != outdeg[v]) { ok = false; break; }
    }
    if (!ok) { fputs("NIE\n", stdout); return 0; }

    for (int i = 1; i <= n; ++i) headOut[i] = -1;
    int numSuper = 0, flatLen = 0;
    int covered = 0;
    // forced paths
    for (int e = 0; e < m; ++e) {
        if (reqE[e] && predE[e] == 0) {
            int sid = numSuper++;
            int startV = eu[e];
            destOff[sid] = flatLen;
            int cur = e;
            int lastV = 0;
            while (cur != -1) {
                ++covered;
                lastV = ev[cur];
                chainDest[flatLen++] = lastV;
                int nx = succE[cur];
                cur = nx ? nx - 1 : -1;
            }
            (void)lastV;
            supStart[sid] = startV;
            destLen[sid] = flatLen - destOff[sid];
            nxtOut[sid] = headOut[startV];
            headOut[startV] = sid;
        }
    }
    if (covered != reqCnt) { fputs("NIE\n", stdout); return 0; }
    // free edges
    for (int e = 0; e < m; ++e) {
        if (!reqE[e]) {
            int sid = numSuper++;
            int startV = eu[e];
            destOff[sid] = flatLen;
            chainDest[flatLen++] = ev[e];
            destLen[sid] = 1;
            supStart[sid] = startV;
            nxtOut[sid] = headOut[startV];
            headOut[startV] = sid;
        }
    }
    // Hierholzer on contracted superedges
    int top = 0, etop = 0, tcnt = 0;
    stackV[top++] = 1;
    while (top > 0) {
        int u = stackV[top - 1];
        int sid = headOut[u];
        if (sid != -1) {
            headOut[u] = nxtOut[sid];
            int v = chainDest[destOff[sid] + destLen[sid] - 1];
            stackV[top++] = v;
            stackE[etop++] = sid;
        } else {
            --top;
            if (etop > 0) tourE[tcnt++] = stackE[--etop];
        }
    }
    if (tcnt != numSuper) { fputs("NIE\n", stdout); return 0; }

    // expand and verify
    static int route[MAXM + 2];
    int rc = 0;
    route[rc++] = 1;
    int cur = 1;
    for (int idx = tcnt - 1; idx >= 0; --idx) {
        int sid = tourE[idx];
        if (supStart[sid] != cur) { fputs("NIE\n", stdout); return 0; }
        int off = destOff[sid], len = destLen[sid];
        for (int q = 0; q < len; ++q) route[rc++] = chainDest[off + q];
        cur = chainDest[off + len - 1];
    }
    if (rc != m + 1 || route[0] != 1 || cur != 1) { fputs("NIE\n", stdout); return 0; }
    // output
    static char obuf[1 << 22];
    size_t olen = 0;
    const char *tak = "TAK\n";
    for (int i = 0; tak[i]; ++i) obuf[olen++] = tak[i];
    for (int i = 0; i < rc; ++i) {
        int x = route[i];
        char tmp[12]; int tl = 0;
        do { tmp[tl++] = char('0' + x % 10); x /= 10; } while (x);
        if (olen + tl + 1 > sizeof(obuf)) { fwrite(obuf, 1, olen, stdout); olen = 0; }
        while (tl) obuf[olen++] = tmp[--tl];
        obuf[olen++] = '\n';
        if (olen > sizeof(obuf) - 16) { fwrite(obuf, 1, olen, stdout); olen = 0; }
    }
    fwrite(obuf, 1, olen, stdout);
    return 0;
}

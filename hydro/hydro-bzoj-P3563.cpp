#include <bits/stdc++.h>
using namespace std;
// bzoj-P3563 DZY Loves Chinese
// Build any spanning tree. Give each non-tree edge a random 64-bit tag.
// A tree edge gets the xor of the tags of all non-tree edges whose
// fundamental cycle uses it (subtree xor trick).
// Claim: for a deleted set S, the graph stays connected iff the 64-bit
// values of S are linearly independent over GF(2). A cut inside S always
// xor-sums to zero; a spurious dependence appears with probability 2^-64.
namespace io {
const int BUF = 1 << 16;
char buf[BUF];
int pos = 0, len = 0;
inline int gc() {
    if (pos == len) {
        len = (int)fread(buf, 1, BUF, stdin);
        pos = 0;
        if (len <= 0) return -1;
    }
    return buf[pos++];
}
inline long long rd() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return x;
}
}
const int MAXN = 100002;
const int MAXM = 500002;
int n, m;
int head[MAXN], nxtE[2 * MAXN], toV[2 * MAXN], idE[2 * MAXN], eCnt = 0;
unsigned long long evVal[MAXM];
unsigned long long diffv[MAXN], subv[MAXN];
int dsu[MAXN], ordv[MAXN], parV[MAXN], parE[MAXN], stk[MAXN];
unsigned long long rs = 88172645463325252ULL;
inline unsigned long long rnd64() {
    rs ^= rs << 13;
    rs ^= rs >> 7;
    rs ^= rs << 17;
    if (rs == 0) rs = 1;
    return rs;
}
inline int Find(int x) {
    while (dsu[x] != x) {
        dsu[x] = dsu[dsu[x]];
        x = dsu[x];
    }
    return x;
}
inline void addEdge(int u, int v, int id) {
    toV[eCnt] = v;
    idE[eCnt] = id;
    nxtE[eCnt] = head[u];
    head[u] = eCnt++;
}
inline bool ins(unsigned long long *b, unsigned long long x) {
    if (!x) return false;
    for (int i = 63; i >= 0; i--) {
        if (!((x >> i) & 1ULL)) continue;
        if (!b[i]) {
            b[i] = x;
            return true;
        }
        x ^= b[i];
    }
    return false;
}
int main() {
    n = (int)io::rd();
    m = (int)io::rd();
    for (int i = 1; i <= n; i++) {
        dsu[i] = i;
        head[i] = -1;
        diffv[i] = 0;
    }
    int comps = n;
    for (int i = 1; i <= m; i++) {
        int u = (int)io::rd(), v = (int)io::rd();
        int a = Find(u), b = Find(v);
        if (a != b) {
            dsu[a] = b;
            comps--;
            addEdge(u, v, i);
            addEdge(v, u, i);
        } else {
            unsigned long long r = rnd64();
            evVal[i] = r;
            diffv[u] ^= r;
            diffv[v] ^= r;
        }
    }
    int Q = (int)io::rd();
    if (comps > 1) {
        for (int qi = 0; qi < Q; qi++) {
            long long k = io::rd();
            for (long long j = 0; j < k; j++) io::rd();
            fwrite("Disconnected\n", 1, 13, stdout);
        }
        return 0;
    }
    int cnt = 0, sp = 0;
    parV[1] = -1;
    parE[1] = 0;
    stk[sp++] = 1;
    while (sp) {
        int u = stk[--sp];
        ordv[cnt++] = u;
        for (int e = head[u]; e != -1; e = nxtE[e]) {
            int v = toV[e];
            if (v == parV[u]) continue;
            parV[v] = u;
            parE[v] = idE[e];
            stk[sp++] = v;
        }
    }
    for (int i = 1; i <= n; i++) subv[i] = diffv[i];
    for (int i = cnt - 1; i >= 1; i--) {
        int v = ordv[i];
        subv[parV[v]] ^= subv[v];
    }
    for (int v = 2; v <= n; v++) evVal[parE[v]] = subv[v];
    static char outbuf[1 << 16];
    int opos = 0;
    long long lastans = 0;
    for (int qi = 0; qi < Q; qi++) {
        long long kraw = io::rd();
        long long k = kraw ^ lastans;
        unsigned long long basis[64];
        memset(basis, 0, sizeof(basis));
        bool conn = true;
        for (long long j = 0; j < k; j++) {
            long long craw = io::rd();
            long long c = craw ^ lastans;
            unsigned long long x = 0;
            if (c >= 1 && c <= m) x = evVal[c];
            if (conn) {
                if (!ins(basis, x)) conn = false;
            }
        }
        if (conn) {
            lastans++;
            memcpy(outbuf + opos, "Connected\n", 10);
            opos += 10;
        } else {
            memcpy(outbuf + opos, "Disconnected\n", 13);
            opos += 13;
        }
        if (opos > (1 << 15)) {
            fwrite(outbuf, 1, opos, stdout);
            opos = 0;
        }
    }
    if (opos) fwrite(outbuf, 1, opos, stdout);
    return 0;
}

// P8779 [Lanqiao Cup 2022 Province A] "Partial Sum Deduction"
//
// Problem: an integer array A[1..N] is unknown.  We are given M facts
// "sum(l_i..r_i) = S_i" and Q questions "what is sum(l..r)?", answer
// UNKNOWN when it is not forced by the facts.  All facts are consistent.
//
// Derivation
// ----------
// Let P[0] = 0 and P[i] = A[1] + ... + A[i] (prefix sums).  Then
//     sum(l..r) = P[r] - P[l-1].
// So a known fact sum(l..r) = S is exactly the linear relation
//     P[r] - P[l-1] = S,
// i.e. an edge between node l-1 and node r carrying the difference S.
// A question sum(l..r) is answerable iff l-1 and r lie in the same connected
// component of the graph formed by the M facts: inside one component all
// P-values are fixed up to a common additive constant, so the difference
// P[r] - P[l-1] is fixed; across components no relation exists, hence UNKNOWN.
//
// Weighted DSU
// ------------
// fa[x]  : parent of x
// d[x]   : P[x] - P[fa[x]]   (weight of x towards its parent)
// find(x): returns the root r and compresses the path so that afterwards
//          d[x] = P[x] - P[r].
// unite(u, v, S) with the relation P[u] - P[v] = S:
//     ru = find(u), rv = find(v)  =>  d[u] = P[u]-P[ru], d[v] = P[v]-P[rv]
//     P[u] - P[v] = S
//     (P[ru] + d[u]) - (P[rv] + d[v]) = S
//     d[ru] = P[ru] - P[rv] = S - d[u] + d[v], then fa[ru] = rv.
// query(l, r): u = r, v = l-1; if find(u) == find(v) the answer is
//     P[r] - P[l-1] = d[u] - d[v], otherwise UNKNOWN.
//
// find() is iterative on purpose: with N up to 1e5 and no union by rank the
// parent chain may be long, and a recursive find could blow the stack.
//
// Complexity: O((N + M + Q) * alpha(N)) time, O(N) memory.
// Ranges: |S| <= 1e12 and |P| <= 1e5 * 1e12 = 1e17, so signed 64-bit suffices.

#include <cstdio>
#include <cstring>

static const int MAXN = 100000 + 5;

static int fa[MAXN];
static long long d[MAXN];   // d[x] = P[x] - P[fa[x]]

// Iterative find with path compression; afterwards d[x] = P[x] - P[root].
static int find(int x) {
    int r = x;
    long long w = 0;                    // w = P[x] - P[r]
    while (fa[r] != r) {
        w += d[r];
        r = fa[r];
    }
    // Second pass: reparent every node on the path directly to the root and
    // rewrite its weight relative to the root.
    int cur = x;
    long long curw = w;                 // curw = P[cur] - P[r]
    while (fa[cur] != cur) {
        int p = fa[cur];
        long long dp = d[cur];          // P[cur] - P[p]
        fa[cur] = r;
        d[cur] = curw;
        curw -= dp;
        cur = p;
    }
    return r;
}

// Add the relation P[u] - P[v] = s.
static void unite(int u, int v, long long s) {
    int ru = find(u), rv = find(v);
    if (ru == rv) return;               // facts are consistent: nothing to do
    fa[ru] = rv;
    d[ru] = s - d[u] + d[v];            // P[ru] - P[rv]
}

// ----------------------------- fast I/O -------------------------------------
static char inbuf[1 << 20];
static int inlen = 0, inpos = 0;

static inline int readChar() {
    if (inpos == inlen) {
        inlen = (int)fread(inbuf, 1, sizeof(inbuf), stdin);
        inpos = 0;
        if (inlen <= 0) return -1;
    }
    return inbuf[inpos++];
}

static inline long long readInt() {
    int c = readChar();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = readChar();
    int sign = 1;
    if (c == '-') { sign = -1; c = readChar(); }
    long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = readChar();
    }
    return sign * x;
}

static char outbuf[1 << 20];
static int outlen = 0;

static inline void outFlush() {
    if (outlen) {
        fwrite(outbuf, 1, outlen, stdout);
        outlen = 0;
    }
}

static inline void writeChar(char c) {
    if (outlen == (int)sizeof(outbuf)) outFlush();
    outbuf[outlen++] = c;
}

static inline void writeInt(long long x) {
    if (x == 0) { writeChar('0'); writeChar('\n'); return; }
    if (x < 0) { writeChar('-'); x = -x; }
    char tmp[24];
    int t = 0;
    while (x > 0) { tmp[t++] = (char)('0' + x % 10); x /= 10; }
    while (t > 0) writeChar(tmp[--t]);
    writeChar('\n');
}

static inline void writeUnknown() {
    const char *s = "UNKNOWN\n";
    for (int i = 0; i < 8; ++i) writeChar(s[i]);
}

int main() {
    int n = (int)readInt();
    int m = (int)readInt();
    int q = (int)readInt();
    if (n < 0) return 0;

    for (int i = 0; i <= n; ++i) {
        fa[i] = i;
        d[i] = 0;
    }

    // Facts: sum(l..r) = s  <=>  P[r] - P[l-1] = s.
    for (int i = 0; i < m; ++i) {
        int l = (int)readInt();
        int r = (int)readInt();
        long long s = readInt();
        unite(r, l - 1, s);
    }

    // Questions: P[r] - P[l-1] is known iff r and l-1 share a component.
    for (int i = 0; i < q; ++i) {
        int l = (int)readInt();
        int r = (int)readInt();
        int u = r, v = l - 1;
        int ru = find(u), rv = find(v);
        if (ru == rv) {
            // Both d-values are now relative to the same root.
            writeInt(d[u] - d[v]);
        } else {
            writeUnknown();
        }
    }
    outFlush();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;

static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen == 0) return -1; }
    return ibuf[ipos++];
}
static inline int readInt() {
    int c = gc();
    while (c != '-' && (c < '0' || c > '9')) { if (c == -1) return 0; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

int main() {
    int n = readInt();
    if (n <= 0) return 0;
    vector<int> s(n + 1), indeg(n + 1, 0);
    for (int i = 1; i <= n; i++) { s[i] = readInt(); indeg[s[i]]++; }
    vector<unsigned char> zeroDeg(n + 1, 0);
    for (int i = 1; i <= n; i++) if (indeg[i] == 0) zeroDeg[i] = 1;

    // Peel tree nodes (leaves first): Kahn on in-degree
    vector<int> q(n + 1);
    int head = 0, tail = 0;
    for (int i = 1; i <= n; i++) if (indeg[i] == 0) q[tail++] = i;
    vector<int> order;
    order.reserve(n);
    while (head < tail) {
        int u = q[head++];
        order.push_back(u);
        int p = s[u];
        if (--indeg[p] == 0) q[tail++] = p;
    }
    int m = (int)order.size();
    // indeg[i] > 0 iff i is on a cycle now

    // tree DP
    vector<long long> dp0(n + 1, 0), dp1(n + 1, 1);
    for (int k = 0; k < m; k++) {
        int u = order[k], p = s[u];
        dp1[p] += dp0[u];
        dp0[p] += max(dp0[u], dp1[u]);
    }

    vector<int> comp(n + 1, -1);
    vector<long long> sz(n + 1, 0);
    vector<unsigned char> hasTree(n + 1, 0);
    vector<long long> zeroCnt(n + 1, 0);
    int cid = 0;
    long long mis = 0;
    // walk each cycle
    for (int i = 1; i <= n; i++) {
        if (indeg[i] == 0 || comp[i] != -1) continue;
        int u = i;
        int len = 0;
        while (comp[u] == -1) { comp[u] = cid; u = s[u]; len++; }
        if (len == 1) {
            // self-loop: this node always shoots itself, cannot be a survivor
            mis += dp0[i];
        } else {
            int c0 = i;
            // case A: first not selected
            long long p0 = dp0[c0], p1 = -(1LL << 60);
            u = s[c0];
            for (int k = 1; k < len; k++) {
                long long n0 = max(p0, p1) + dp0[u];
                long long n1 = p0 + dp1[u];
                p0 = n0; p1 = n1;
                u = s[u];
            }
            long long caseA = max(p0, p1);
            // case B: first selected, last not selected
            p0 = -(1LL << 60); p1 = dp1[c0];
            u = s[c0];
            for (int k = 1; k < len; k++) {
                long long n0 = max(p0, p1) + dp0[u];
                long long n1 = p0 + dp1[u];
                p0 = n0; p1 = n1;
                u = s[u];
            }
            long long caseB = p0;
            mis += max(caseA, caseB);
        }
        cid++;
    }
    // propagate component ids from cycle into trees, reverse peel order (parent before child)
    for (int k = m - 1; k >= 0; k--) {
        int u = order[k];
        comp[u] = comp[s[u]];
    }
    for (int i = 1; i <= n; i++) {
        int c = comp[i];
        sz[c]++;
        if (zeroDeg[i]) zeroCnt[c]++;
        if (indeg[i] == 0) hasTree[c] = 1; // non-cycle node
    }
    long long maxDeath = 0;
    for (int c = 0; c < cid; c++) {
        if (!hasTree[c]) maxDeath += max(1LL, sz[c] - 1);
        else maxDeath += sz[c] - zeroCnt[c];
    }
    long long minDeath = n - mis;
    printf("%lld %lld\n", minDeath, maxDeath);
    return 0;
}

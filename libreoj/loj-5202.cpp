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
    while (c < '0' || c > '9') { if (c == -1) return 0; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
static inline long long readLL() {
    int c = gc();
    while (c < '0' || c > '9') { if (c == -1) return 0; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

int main() {
    int T = readInt();
    while (T--) {
        int n = readInt();
        if (n <= 0) { printf("0\n"); continue; }
        int V = 2 * n;
        vector<int> a(n), b(n);
        vector<long long> c(n);
        vector<int> deg(V + 1, 0);
        vector<long long> star(V + 1, 0);
        for (int i = 0; i < n; i++) {
            int x = readInt(), y = readInt();
            long long z = readLL();
            a[i] = x; b[i] = y; c[i] = z;
            deg[x]++; deg[y]++;
            star[x] += z; star[y] += z;
        }
        long long ans = 0;
        for (int v = 1; v <= V; v++) if (star[v] > ans) ans = star[v];

        // Build oriented graph (low degree/id -> high degree/id)
        vector<int> off(V + 2, 0);
        // first count outdegree per source
        for (int i = 0; i < n; i++) {
            int u = a[i], v = b[i];
            if (deg[u] < deg[v] || (deg[u] == deg[v] && u < v)) off[u]++;
            else off[v]++;
        }
        for (int v = 1; v <= V; v++) off[v] += off[v - 1];
        // off[v] is now end offset (prefix sum up to v); fill from end so off[v] becomes start
        vector<int> to(n);
        vector<long long> wt(n);
        for (int i = n - 1; i >= 0; i--) {
            int u = a[i], v = b[i];
            if (deg[u] < deg[v] || (deg[u] == deg[v] && u < v)) {
                int pos = --off[u]; to[pos] = v; wt[pos] = c[i];
            } else {
                int pos = --off[v]; to[pos] = u; wt[pos] = c[i];
            }
        }
        off[V + 1] = n;
        // max outgoing weight for each vertex
        vector<long long> maxOut(V + 2, 0);
        for (int u = 1; u <= V; u++) {
            long long mx = 0;
            for (int j = off[u]; j < off[u + 1]; j++) if (wt[j] > mx) mx = wt[j];
            maxOut[u] = mx;
        }
        vector<int> mark(V + 1, 0);
        vector<long long> markW(V + 1, 0);
        for (int u = 1; u <= V; u++) {
            int lu = off[u], ru = off[u + 1];
            if (ru - lu < 2) continue;
            for (int j = lu; j < ru; j++) { int v = to[j]; mark[v] = u; markW[v] = wt[j]; }
            long long mu = maxOut[u];
            for (int j = lu; j < ru; j++) {
                int v = to[j];
                long long wuv = wt[j];
                if (wuv + mu + maxOut[v] <= ans) continue;
                int lv = off[v], rv = off[v + 1];
                for (int k = lv; k < rv; k++) {
                    int w = to[k];
                    if (mark[w] == u) {
                        long long val = wuv + wt[k] + markW[w];
                        if (val > ans) ans = val;
                    }
                }
            }
        }
        printf("%lld\n", ans);
    }
    return 0;
}

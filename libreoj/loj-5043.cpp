#include <bits/stdc++.h>
using namespace std;

namespace {
static char ibuf[1 << 20];
static size_t ipos = 0, ilen = 0;
inline int readInt() {
    char c;
    while (true) {
        if (ipos >= ilen) { ilen = fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (!ilen) return 0; }
        c = ibuf[ipos++];
        if (c > ' ') break;
    }
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        if (ipos >= ilen) { ilen = fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (!ilen) { c = 0; break; } }
        c = ibuf[ipos++];
    }
    return x;
}
}

int main() {
    int n = readInt();
    if (n <= 0) return 0;
    int m = n - 1;
    vector<int> head(n + 1, -1), deg(n + 1, 0);
    vector<int> to(2 * m), nxt(2 * m);
    int ec = 0;
    for (int i = 0; i < m; i++) {
        int a = readInt(), b = readInt();
        to[ec] = b; nxt[ec] = head[a]; head[a] = ec++;
        to[ec] = a; nxt[ec] = head[b]; head[b] = ec++;
        deg[a]++; deg[b]++;
    }
    vector<int> parent(n + 1, 0), order;
    order.reserve(n);
    vector<int> st;
    st.reserve(n);
    st.push_back(1);
    parent[1] = -1;
    while (!st.empty()) {
        int u = st.back(); st.pop_back();
        order.push_back(u);
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (v == parent[u]) continue;
            parent[v] = u;
            st.push_back(v);
        }
    }
    vector<long long> down(n + 1, 0);
    long long ans = 0;
    const long long NEG = -(1LL << 60);
    for (int idx = n - 1; idx >= 0; idx--) {
        int u = order[idx];
        long long best1 = NEG, best2 = NEG;
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (v == parent[u]) continue;
            long long val = down[v] - 2;
            if (val > best1) { best2 = best1; best1 = val; }
            else if (val > best2) { best2 = val; }
        }
        down[u] = deg[u] + max(0LL, best1);
        // Only paths with at least one edge are legal routes.
        if (best1 != NEG) ans = max(ans, (long long)deg[u] + best1);
        if (best2 != NEG) ans = max(ans, (long long)deg[u] + best1 + best2);
    }
    printf("%lld\n", ans);
    return 0;
}
// Time: O(n), Memory: O(n)
// Fix (r55): original DP took max with deg[u] (a 0-edge "path"),
// which overcounts by allowing a single vertex with all incident edges
// blocked (e.g. star center). Route must use >=1 street.

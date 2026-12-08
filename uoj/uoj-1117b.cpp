// UOJ #1117 【UER #14】蛋糕
#include <cstdio>
#include <cstring>
#include <climits>
#include <algorithm>
#include <vector>
#include <functional>

static char ibuf[1 << 24];
static size_t ip = 0, il = 0;
static inline int gc() {
    if (ip >= il) { il = fread(ibuf, 1, sizeof(ibuf), stdin); ip = 0; if (!il) return -1; }
    return (unsigned char)ibuf[ip++];
}
static inline bool readInt(long long &v) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    if (neg) v = -v;
    return true;
}

static char obuf[1 << 24];
static size_t op = 0;
static inline void putYes() {
    if (op + 8 > sizeof(obuf)) { fwrite(obuf, 1, op, stdout); op = 0; }
    memcpy(obuf + op, "Yes\n", 4); op += 4;
}
static inline void putNo() {
    if (op + 8 > sizeof(obuf)) { fwrite(obuf, 1, op, stdout); op = 0; }
    memcpy(obuf + op, "No\n", 3); op += 3;
}

int main() {
    std::vector<int> par, a, cnt, start, child, order, queue_;
    std::vector<long long> m, scratch;

    while (true) {
        long long c_, t_;
        if (!readInt(c_)) break;
        if (!readInt(t_)) break;
        int t = (int)t_;
        for (int tc = 0; tc < t; tc++) {
            long long n_, q_;
            if (!readInt(n_)) return 0;
            if (!readInt(q_)) return 0;
            int n = (int)n_, q = (int)q_;

            par.assign(n + 1, 0);
            a.assign(n + 1, 0);
            for (int i = 2; i <= n; i++) { long long v; readInt(v); par[i] = (int)v; }
            for (int i = 1; i <= n; i++) { long long v; readInt(v); a[i] = (int)v; }

            // CSR children lists
            cnt.assign(n + 2, 0);
            for (int i = 2; i <= n; i++) cnt[par[i]]++;
            start.assign(n + 2, 0);
            for (int i = 1; i <= n; i++) start[i + 1] = start[i] + cnt[i];
            child.assign(n - 1 + 1, 0);
            std::vector<int> fill_(start.begin(), start.begin() + n + 2);
            for (int i = 2; i <= n; i++) child[fill_[par[i]]++] = i;

            // BFS order from root
            order.clear(); order.reserve(n);
            size_t qh = 0;
            order.push_back(1);
            while (qh < order.size()) {
                int u = order[qh++];
                for (int e = start[u]; e < start[u + 1]; e++) order.push_back(child[e]);
            }

            m.assign(n + 1, 0);
            scratch.assign(n + 1, 0);
            for (int idx = n - 1; idx >= 0; idx--) {
                int u = order[idx];
                int b = start[u], e2 = start[u + 1];
                if (b == e2) { m[u] = n; continue; }           // leaf: any value 0..n
                if (a[u] == 1) {                                // min node
                    long long best = LLONG_MAX;
                    for (int e = b; e < e2; e++) if (m[child[e]] < best) best = m[child[e]];
                    m[u] = best;
                } else {                                        // mex node
                    int k = e2 - b;
                    for (int e = b; e < e2; e++) scratch[e - b] = m[child[e]];
                    std::sort(scratch.begin(), scratch.begin() + k, std::greater<long long>());
                    long long P = LLONG_MAX, M = 0;
                    for (int j = 1; j <= k; j++) {
                        long long cand = scratch[j - 1] + j;
                        if (cand < P) P = cand;
                        if (P >= j) M = j; else break;
                    }
                    m[u] = M;
                }
            }

            long long cap = m[1];
            for (int i = 0; i < q; i++) {
                long long x; readInt(x);
                if (x >= 0 && x <= cap) putYes(); else putNo();
            }
        }
        break;  // input has exactly one (c,t) block
    }
    if (op) fwrite(obuf, 1, op, stdout);
    return 0;
}

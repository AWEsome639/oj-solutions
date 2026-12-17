#include <bits/stdc++.h>
using namespace std;

namespace IO {
    static const int SZ = 1 << 22;
    char buf[SZ];
    int idx, size;
    inline char getc() {
        if (idx >= size) { size = (int)fread(buf, 1, SZ, stdin); idx = 0; if (!size) return 0; }
        return buf[idx++];
    }
    template<class T> bool readInt(T &out) {
        char c; T sign = 1;
        do { c = getc(); if (!c) return false; } while (c <= ' ');
        if (c == '-') { sign = -1; c = getc(); }
        T val = 0;
        while (c >= '0' && c <= '9') { val = val * 10 + (c - '0'); c = getc(); }
        out = val * sign;
        return true;
    }
}

struct EdgeHash {
    vector<unsigned long long> keys;
    size_t mask;
    void init(int m) {
        size_t cap = 8;
        size_t need = (size_t)m * 4 + 8;
        while (cap < need) cap <<= 1;
        keys.assign(cap, ~0ULL);
        mask = cap - 1;
    }
    static inline unsigned long long keyOf(int u, int v) {
        if (u > v) swap(u, v);
        return ((unsigned long long)u << 32) | (unsigned int)v;
    }
    inline void insert(int u, int v) {
        unsigned long long k = keyOf(u, v);
        unsigned long long h = k * 11995408973635179863ULL;
        h ^= h >> 33;
        size_t pos = (size_t)h & mask;
        while (keys[pos] != ~0ULL && keys[pos] != k) pos = (pos + 1) & mask;
        keys[pos] = k;
    }
    inline bool exists(int u, int v) const {
        unsigned long long k = keyOf(u, v);
        unsigned long long h = k * 11995408973635179863ULL;
        h ^= h >> 33;
        size_t pos = (size_t)h & mask;
        while (true) {
            unsigned long long cur = keys[pos];
            if (cur == ~0ULL) return false;
            if (cur == k) return true;
            pos = (pos + 1) & mask;
        }
    }
};

int main() {
    int T;
    if (!IO::readInt(T)) return 0;
    string out;
    while (T--) {
        int n, m;
        IO::readInt(n); IO::readInt(m);
        vector<vector<int>> adj(n + 1);
        EdgeHash eh; eh.init(m);
        for (int i = 0; i < m; i++) {
            int a, b; IO::readInt(a); IO::readInt(b);
            adj[a].push_back(b); adj[b].push_back(a);
            eh.insert(a, b);
        }
        if (n < 4 || m < 5) { out += "NIE\n"; continue; }
        vector<int> deg(n + 1);
        int maxdeg = 0;
        for (int i = 1; i <= n; i++) { deg[i] = (int)adj[i].size(); if (deg[i] > maxdeg) maxdeg = deg[i]; }
        int B = (int)sqrt(2.0 * m) + 1;
        if (B < 2) B = 2;

        vector<int> par(B + 2), siz(B + 2), ecnt(B + 2), degIn(B + 2);
        vector<int> parH(n + 1), sizH(n + 1), ecntH(n + 1), degInH(n + 1);
        vector<int> mark(n + 1, 0), loc(n + 1, 0);
        int stamp = 0;
        bool found = false;
        int ansA = 0, ansB = 0, ansC = 0, ansD = 0;

        for (int c = 1; c <= n && !found; c++) {
            int d = deg[c];
            if (d < 3) continue;
            if (d <= B) {
                const vector<int> &N = adj[c];
                for (int i = 0; i < d; i++) { par[i] = i; siz[i] = 1; ecnt[i] = 0; degIn[i] = 0; }
                for (int i = 0; i < d && !found; i++) {
                    int u = N[i];
                    for (int j = i + 1; j < d; j++) {
                        int v = N[j];
                        if (!eh.exists(u, v)) continue;
                        degIn[i]++; degIn[j]++;
                        int ri = i; while (par[ri] != ri) { par[ri] = par[par[ri]]; ri = par[ri]; }
                        int rj = j; while (par[rj] != rj) { par[rj] = par[par[rj]]; rj = par[rj]; }
                        if (ri != rj) {
                            if (siz[ri] < siz[rj]) swap(ri, rj);
                            par[rj] = ri;
                            siz[ri] += siz[rj];
                            ecnt[ri] += ecnt[rj] + 1;
                        } else ecnt[ri]++;
                    }
                    if (found) break;
                }
                int badroot = -1;
                if (!found) {
                    for (int i = 0; i < d; i++) {
                        if (par[i] == i) {
                            long long need = (long long)siz[i] * (siz[i] - 1) / 2;
                            if ((long long)ecnt[i] != need) { badroot = i; break; }
                        }
                    }
                }
                if (badroot >= 0) {
                    int x = -1;
                    for (int i = 0; i < d; i++) {
                        int r = i; while (par[r] != r) { par[r] = par[par[r]]; r = par[r]; }
                        if (r == badroot && degIn[i] < siz[badroot] - 1) { x = i; break; }
                    }
                    int y = -1;
                    for (int j = 0; j < d; j++) {
                        if (j == x) continue;
                        int r = j; while (par[r] != r) { par[r] = par[par[r]]; r = par[r]; }
                        if (r == badroot && !eh.exists(N[x], N[j])) { y = j; break; }
                    }
                    // BFS inside induced graph of N(c)
                    vector<vector<int>> ladj(d);
                    for (int i = 0; i < d; i++)
                        for (int j = i + 1; j < d; j++)
                            if (eh.exists(N[i], N[j])) { ladj[i].push_back(j); ladj[j].push_back(i); }
                    vector<int> prev(d, -1), qq(d);
                    int qh = 0, qt = 0;
                    prev[x] = x; qq[qt++] = x;
                    while (qh < qt && prev[y] == -1) {
                        int u = qq[qh++];
                        for (size_t k = 0; k < ladj[u].size(); k++) {
                            int v = ladj[u][k];
                            if (prev[v] == -1) { prev[v] = u; qq[qt++] = v; if (v == y) break; }
                        }
                    }
                    vector<int> path;
                    int cur = y;
                    while (cur != x) { path.push_back(cur); cur = prev[cur]; }
                    path.push_back(x);
                    reverse(path.begin(), path.end());
                    // p0 - p1 - p2 is an induced P3
                    ansA = N[path[0]]; ansB = N[path[2]]; ansC = N[path[1]]; ansD = c;
                    found = true;
                }
            } else {
                const vector<int> &N = adj[c];
                stamp++;
                for (int i = 0; i < d; i++) {
                    int u = N[i];
                    mark[u] = stamp; loc[u] = i;
                    parH[i] = i; sizH[i] = 1; ecntH[i] = 0; degInH[i] = 0;
                }
                for (int i = 0; i < d; i++) {
                    int u = N[i];
                    for (size_t k = 0; k < adj[u].size(); k++) {
                        int v = adj[u][k];
                        if (mark[v] != stamp) continue;
                        int j = loc[v];
                        if (i >= j) continue;
                        degInH[i]++; degInH[j]++;
                        int ri = i; while (parH[ri] != ri) { parH[ri] = parH[parH[ri]]; ri = parH[ri]; }
                        int rj = j; while (parH[rj] != rj) { parH[rj] = parH[parH[rj]]; rj = parH[rj]; }
                        if (ri != rj) {
                            if (sizH[ri] < sizH[rj]) swap(ri, rj);
                            parH[rj] = ri;
                            sizH[ri] += sizH[rj];
                            ecntH[ri] += ecntH[rj] + 1;
                        } else ecntH[ri]++;
                    }
                }
                int badroot = -1;
                for (int i = 0; i < d; i++) {
                    if (parH[i] == i) {
                        long long need = (long long)sizH[i] * (sizH[i] - 1) / 2;
                        if ((long long)ecntH[i] != need) { badroot = i; break; }
                    }
                }
                if (badroot >= 0) {
                    int x = -1;
                    for (int i = 0; i < d; i++) {
                        int r = i; while (parH[r] != r) { parH[r] = parH[parH[r]]; r = parH[r]; }
                        if (r == badroot && degInH[i] < sizH[badroot] - 1) { x = i; break; }
                    }
                    int y = -1;
                    for (int j = 0; j < d; j++) {
                        if (j == x) continue;
                        int r = j; while (parH[r] != r) { parH[r] = parH[parH[r]]; r = parH[r]; }
                        if (r == badroot && !eh.exists(N[x], N[j])) { y = j; break; }
                    }
                    vector<int> prev(d, -1), qq(d);
                    int qh = 0, qt = 0;
                    prev[x] = x; qq[qt++] = x;
                    while (qh < qt && prev[y] == -1) {
                        int idx = qq[qh++];
                        int u = N[idx];
                        for (size_t k = 0; k < adj[u].size(); k++) {
                            int v = adj[u][k];
                            if (mark[v] != stamp) continue;
                            int j = loc[v];
                            if (prev[j] == -1) { prev[j] = idx; qq[qt++] = j; if (j == y) break; }
                        }
                    }
                    vector<int> path;
                    int cur = y;
                    while (cur != x) { path.push_back(cur); cur = prev[cur]; }
                    path.push_back(x);
                    reverse(path.begin(), path.end());
                    ansA = N[path[0]]; ansB = N[path[2]]; ansC = N[path[1]]; ansD = c;
                    found = true;
                }
            }
        }
        if (!found) out += "NIE\n";
        else {
            out += "TAK\n";
            char tmp[128];
            snprintf(tmp, sizeof(tmp), "%d %d %d %d\n", ansA, ansB, ansC, ansD);
            out += tmp;
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}

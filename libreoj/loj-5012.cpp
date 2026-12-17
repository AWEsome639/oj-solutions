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

int main() {
    int n, m, k;
    if (!IO::readInt(n)) return 0;
    IO::readInt(m); IO::readInt(k);
    vector<vector<int>> g(n);
    for (int i = 0; i < m; i++) {
        int a, b; IO::readInt(a); IO::readInt(b); a--; b--;
        g[a].push_back(b); g[b].push_back(a);
    }
    vector<int> head(n, -1), qnext(k), qt(k);
    vector<long long> qd(k);
    for (int i = 0; i < k; i++) {
        int s, t; long long d;
        IO::readInt(s); IO::readInt(t); IO::readInt(d);
        s--; t--;
        qt[i] = t; qd[i] = d; qnext[i] = head[s]; head[s] = i;
    }
    vector<char> ans(k, 0);
    int N2 = 2 * n;
    vector<int> dist(N2), q(N2);
    for (int s = 0; s < n; s++) {
        if (head[s] == -1) continue;
        if (g[s].empty()) continue; // no walk of positive length exists from isolated s
        for (int i = 0; i < N2; i++) dist[i] = -1;
        int qh = 0, qt_ = 0;
        int st = s << 1;
        dist[st] = 0; q[qt_++] = st;
        while (qh < qt_) {
            int cur = q[qh++];
            int v = cur >> 1, p = cur & 1, nd = dist[cur] + 1, np = p ^ 1;
            const vector<int> &adjv = g[v];
            for (size_t j = 0; j < adjv.size(); j++) {
                int ns = (adjv[j] << 1) | np;
                if (dist[ns] == -1) { dist[ns] = nd; q[qt_++] = ns; }
            }
        }
        for (int it = head[s]; it != -1; it = qnext[it]) {
            long long d = qd[it];
            int val = dist[(qt[it] << 1) | (int)(d & 1)];
            ans[it] = (val != -1 && (long long)val <= d) ? 1 : 0;
        }
    }
    string out;
    out.reserve((size_t)k * 4);
    for (int i = 0; i < k; i++) out += ans[i] ? "TAK\n" : "NIE\n";
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
static const int BUFSZ = 1 << 25;
static char inbuf[BUFSZ];
int inlen, inpos;
inline int rc() {
    if (inpos >= inlen) { inlen = (int)fread(inbuf, 1, BUFSZ, stdin); inpos = 0; if (!inlen) return -1; }
    return inbuf[inpos++];
}
bool readInt(int &x) {
    int c; while ((c = rc()) != -1 && (c < '0' || c > '9')) {}
    if (c == -1) return false;
    x = 0; while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = rc(); }
    return true;
}
int main() {
    int T;
    if (!readInt(T)) return 0;
    string out;
    while (T--) {
        int n, m; readInt(n); readInt(m);
        vector<vector<int>> g(n);
        vector<int> deg(n, 0);
        for (int i = 0; i < m; i++) {
            int u, v; readInt(u); readInt(v); --u; --v;
            g[u].push_back(v); g[v].push_back(u);
            deg[u]++; deg[v]++;
        }
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
        for (int i = 0; i < n; i++) pq.push({deg[i], i});
        vector<char> alive(n, 1);
        vector<int> order; order.reserve(n);
        vector<int> degAt; degAt.reserve(n);
        while ((int)order.size() < n) {
            auto pr = pq.top(); pq.pop();
            int d = pr.first, v = pr.second;
            if (!alive[v] || d != deg[v]) continue;
            alive[v] = 0;
            order.push_back(v);
            degAt.push_back(d);
            for (int u : g[v]) {
                if (alive[u]) {
                    deg[u]--;
                    pq.push({deg[u], u});
                }
            }
        }
        int dmax = 0;
        for (int x : degAt) dmax = max(dmax, x);
        int pos = 0;
        while (pos < n && degAt[pos] != dmax) pos++;
        // lively set = order[pos..n-1]
        int szA = n - pos;
        // greedy coloring in reverse peeling order
        vector<int> color(n, -1);
        vector<vector<int>> classes(dmax + 1);
        vector<int> mark(dmax + 2, 0);
        int stamp = 0;
        for (int idx = n - 1; idx >= 0; idx--) {
            int v = order[idx];
            stamp++;
            for (int u : g[v]) {
                if (color[u] >= 0 && color[u] <= dmax) mark[color[u]] = stamp;
            }
            int c = 0;
            while (c <= dmax && mark[c] == stamp) c++;
            color[v] = c;
            if (c <= dmax) classes[c].push_back(v);
        }
        int bestC = 0;
        for (int c = 0; c <= dmax; c++) if (classes[c].size() > classes[bestC].size()) bestC = c;
        int q = n / (dmax + 1);
        out += to_string(szA);
        for (int i = pos; i < n; i++) { out.push_back(' '); out += to_string(order[i] + 1); }
        out.push_back('\n');
        out += to_string(q);
        for (int i = 0; i < q; i++) { out.push_back(' '); out += to_string(classes[bestC][i] + 1); }
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}

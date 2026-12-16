#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll MOD = 998244353;

struct FastScanner {
    static const int BUFSIZE = 1 << 20;
    char buf[BUFSIZE];
    int idx, size;
    FastScanner() : idx(0), size(0) {}
    inline char getch() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size <= 0) return 0;
        }
        return buf[idx++];
    }
    bool readInt(int &out) {
        char c;
        do { c = getch(); if (!c) return false; } while (c <= ' ');
        int sign = 1;
        if (c == '-') { sign = -1; c = getch(); }
        int x = 0;
        while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getch(); }
        out = x * sign;
        return true;
    }
    bool readLL(ll &out) {
        char c;
        do { c = getch(); if (!c) return false; } while (c <= ' ');
        int sign = 1;
        if (c == '-') { sign = -1; c = getch(); }
        ll x = 0;
        while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getch(); }
        out = x * sign;
        return true;
    }
};

int main() {
    freopen("call.in", "r", stdin);
    freopen("call.out", "w", stdout);
    FastScanner fs;
    int n;
    if (!fs.readInt(n)) return 0;
    vector<ll> a(n + 1);
    for (int i = 1; i <= n; ++i) fs.readLL(a[i]);
    int m;
    fs.readInt(m);
    vector<int> type(m + 1), P(m + 1);
    vector<ll> V(m + 1), mul(m + 1, 1);
    vector<vector<int> > ch(m + 1);
    for (int j = 1; j <= m; ++j) {
        fs.readInt(type[j]);
        if (type[j] == 1) {
            fs.readInt(P[j]);
            fs.readLL(V[j]);
        } else if (type[j] == 2) {
            fs.readLL(V[j]);
        } else {
            int c;
            fs.readInt(c);
            ch[j].resize(c);
            for (int k = 0; k < c; ++k) fs.readInt(ch[j][k]);
        }
    }
    int Q;
    fs.readInt(Q);
    vector<int> seq(Q);
    for (int i = 0; i < Q; ++i) fs.readInt(seq[i]);

    // virtual root 0 holds the top-level call sequence as its children
    ch[0] = seq;
    type[0] = 3;

    int N = m + 1;
    vector<int> indeg(N, 0);
    for (int u = 0; u < N; ++u)
        for (int v : ch[u]) indeg[v]++;

    vector<int> topo;
    topo.reserve(N);
    vector<int> stk;
    stk.reserve(N);
    for (int u = 0; u < N; ++u) if (indeg[u] == 0) stk.push_back(u);
    // Kahn's algorithm (indegree counts parallel edges, all of which are decremented)
    vector<int> qbuf(N);
    int qh = 0, qt = 0;
    for (int u = 0; u < N; ++u) if (indeg[u] == 0) qbuf[qt++] = u;
    while (qh < qt) {
        int u = qbuf[qh++];
        topo.push_back(u);
        for (int v : ch[u])
            if (--indeg[v] == 0) qbuf[qt++] = v;
    }

    // mul[u]: total multiplier effect of function u (children first)
    for (int idx = (int)topo.size() - 1; idx >= 0; --idx) {
        int u = topo[idx];
        if (type[u] == 2) mul[u] = V[u] % MOD;
        else if (type[u] == 3) {
            ll prod = 1;
            for (int v : ch[u]) prod = prod * mul[v] % MOD;
            mul[u] = prod;
        } else mul[u] = 1;
    }

    // coef[u]: how many times function u is invoked, weighted by later multipliers
    vector<ll> coef(N, 0);
    coef[0] = 1;
    for (int idx = 0; idx < (int)topo.size(); ++idx) {
        int u = topo[idx];
        if (type[u] != 3 || coef[u] == 0) continue;
        int c = (int)ch[u].size();
        ll suf = 1;
        for (int k = c - 1; k >= 0; --k) {
            int v = ch[u][k];
            coef[v] = (coef[v] + coef[u] * suf) % MOD;
            suf = suf * mul[v] % MOD;
        }
    }

    vector<ll> res(n + 1);
    for (int i = 1; i <= n; ++i) res[i] = (a[i] % MOD) * mul[0] % MOD;
    for (int j = 1; j <= m; ++j)
        if (type[j] == 1)
            res[P[j]] = (res[P[j]] + coef[j] * (V[j] % MOD)) % MOD;

    string out;
    out.reserve((size_t)n * 12);
    char tmp[24];
    for (int i = 1; i <= n; ++i) {
        int len = 0;
        ll x = res[i];
        if (x == 0) tmp[len++] = '0';
        while (x > 0) { tmp[len++] = (char)('0' + x % 10); x /= 10; }
        while (len--) out.push_back(tmp[len]);
        out.push_back(i == n ? '\n' : ' ');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}

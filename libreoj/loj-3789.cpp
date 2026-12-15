#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static const ll INF64 = (ll)4e18;

struct FastScanner {
    static const int BUFSIZE = 1 << 20;
    char buf[BUFSIZE];
    int idx, size;
    FastScanner() : idx(0), size(0) {}
    inline char getChar() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size <= 0) return 0;
        }
        return buf[idx++];
    }
    template <class T>
    bool readInt(T &out) {
        char c;
        do {
            c = getChar();
            if (!c) return false;
        } while (c <= ' ');
        bool neg = false;
        if (c == '-') { neg = true; c = getChar(); }
        T val = 0;
        while (c >= '0' && c <= '9') {
            val = val * 10 + (c - '0');
            c = getChar();
        }
        out = neg ? -val : val;
        return true;
    }
};

int n, m, LOG;
vector<vector<pair<int, ll> > > g;
vector<int> dep_, tin, tout_;
vector<vector<int> > up;
vector<vector<ll> > mn;
int timer_ = 0;

void dfs(int root) {
    dep_.assign(n + 1, 0);
    tin.assign(n + 1, 0);
    tout_.assign(n + 1, 0);
    up.assign(LOG, vector<int>(n + 1, root));
    mn.assign(LOG, vector<ll>(n + 1, INF64));
    vector<int> st, iter(n + 1, 0);
    st.reserve(n);
    st.push_back(root);
    tin[root] = ++timer_;
    while (!st.empty()) {
        int u = st.back();
        if (iter[u] < (int)g[u].size()) {
            pair<int, ll> e = g[u][iter[u]++];
            int v = e.first;
            ll w = e.second;
            if (v == up[0][u]) continue;
            up[0][v] = u;
            mn[0][v] = w;
            dep_[v] = dep_[u] + 1;
            tin[v] = ++timer_;
            st.push_back(v);
        } else {
            tout_[u] = ++timer_;
            st.pop_back();
        }
    }
    for (int j = 1; j < LOG; j++)
        for (int u = 1; u <= n; u++) {
            up[j][u] = up[j - 1][up[j - 1][u]];
            mn[j][u] = min(mn[j - 1][u], mn[j - 1][up[j - 1][u]]);
        }
}

inline bool isAnc(int a, int b) {
    return tin[a] <= tin[b] && tout_[a] >= tout_[b];
}

int lca(int a, int b) {
    if (isAnc(a, b)) return a;
    if (isAnc(b, a)) return b;
    for (int j = LOG - 1; j >= 0; j--)
        if (!isAnc(up[j][a], b)) a = up[j][a];
    return up[0][a];
}

// a is an ancestor of b; min edge weight on path a -> b
ll pathMin(int a, int b) {
    ll res = INF64;
    int d = dep_[b] - dep_[a];
    for (int j = 0; j < LOG; j++)
        if ((d >> j) & 1) {
            if (mn[j][b] < res) res = mn[j][b];
            b = up[j][b];
        }
    return res;
}

vector<int> mark_;
int stamp_ = 0;

struct ByTin {
    const vector<int> *tin;
    bool operator()(int a, int b) const { return (*tin)[a] < (*tin)[b]; }
};

int main() {
    FastScanner fs;
    if (!fs.readInt(n)) return 0;
    g.assign(n + 1, vector<pair<int, ll> >());
    for (int i = 1; i < n; i++) {
        int u, v;
        ll w;
        fs.readInt(u); fs.readInt(v); fs.readInt(w);
        g[u].push_back(make_pair(v, w));
        g[v].push_back(make_pair(u, w));
    }
    LOG = 1;
    while ((1 << LOG) <= n) LOG++;
    dfs(1);
    mark_.assign(n + 1, 0);

    fs.readInt(m);
    vector<int> H, S, par, stk;
    vector<ll> gv, dpSum;
    string out;
    out.reserve((size_t)m * 12);

    for (int qi = 0; qi < m; qi++) {
        int k;
        fs.readInt(k);
        H.resize(k);
        for (int i = 0; i < k; i++) fs.readInt(H[i]);
        stamp_++;
        for (int i = 0; i < k; i++) mark_[H[i]] = stamp_;

        ByTin cmp;
        cmp.tin = &tin;
        sort(H.begin(), H.end(), cmp);

        S.clear();
        S.reserve(2 * k + 2);
        for (int i = 0; i < k; i++) S.push_back(H[i]);
        for (int i = 0; i + 1 < k; i++) S.push_back(lca(H[i], H[i + 1]));
        S.push_back(1); // virtual tree root MUST be node 1
        sort(S.begin(), S.end(), cmp);
        S.erase(unique(S.begin(), S.end()), S.end());

        int sz = (int)S.size();
        par.assign(sz, -1);
        gv.assign(sz, INF64);
        dpSum.assign(sz, 0);
        stk.clear();
        stk.reserve(sz);
        stk.push_back(0);
        gv[0] = INF64;
        for (int i = 1; i < sz; i++) {
            while (!isAnc(S[stk.back()], S[i])) stk.pop_back();
            int p = stk.back();
            par[i] = p;
            ll w = pathMin(S[p], S[i]);
            gv[i] = min(gv[p], w);
            stk.push_back(i);
        }

        ll ans = 0;
        for (int i = sz - 1; i >= 0; i--) {
            ll val;
            if (mark_[S[i]] == stamp_) val = gv[i];
            else val = min(gv[i], dpSum[i]);
            if (i == 0) ans = val;
            else dpSum[par[i]] += val;
        }
        char tmp[32];
        int len = snprintf(tmp, sizeof(tmp), "%lld\n", ans);
        out.append(tmp, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
// Time: O((n + sum k) log n), Memory: O(n log n)

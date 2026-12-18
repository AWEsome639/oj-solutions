// LOJ 5813 「NOIP 2026」拆弹 / Luogu P18118
// O((n+q) log n)-ish solution:
//  1) Reroot DP with monotone step functions computes f(C)=minimum possible max power
//     of every directed edge side, hence edge weight w[e]=min(f(C1),f(C2)).
//  2) For threshold X, edges with w[e] > X form one connected subtree T(X)
//     (possibly empty). If nonempty, robot must traverse all its edges; if empty,
//     some single sink vertex can be removed with 0 moves.
//  3) For a tree T with k edges and r teleports, min moves = 2k - (sum of largest
//     min(k, r+1) long-chain lengths when rooted at a diameter endpoint), equivalently
//     2k - maximum edges in a connected subtree with at most r+2 leaves.
//  4) Edges sorted by decreasing w are added as leaves. The long-chain lengths
//     increase by 1 on suffixes; offline event buckets + Fenwick binary lifting answer
//     all queries.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<int,int>;


struct FastInput {
    static const int SZ = 1 << 20;
    char buf[SZ];
    int pos, len;
    FastInput(): pos(0), len(0) {}
    inline char getch() {
        if (pos >= len) {
            len = (int)fread(buf, 1, SZ, stdin);
            pos = 0;
            if (len <= 0) return 0;
        }
        return buf[pos++];
    }
    template<class T>
    inline bool readInt(T &out) {
        char c;
        do {
            c = getch();
            if (!c) return false;
        } while (c <= ' ');
        bool neg = false;
        if (c == '-') { neg = true; c = getch(); }
        T val = 0;
        while (c >= '0' && c <= '9') {
            val = val * 10 + (c - '0');
            c = getch();
        }
        out = neg ? -val : val;
        return true;
    }
};

static inline void appendInt(string &s, long long x) {
    if (x == 0) { s.push_back('0'); return; }
    if (x < 0) { s.push_back('-'); x = -x; }
    char tmp[24];
    int n = 0;
    while (x > 0) { tmp[n++] = char('0' + x % 10); x /= 10; }
    while (n--) s.push_back(tmp[n]);
}

static const int MAXN = 200000 + 5;
int n, q;
int a[MAXN], b[MAXN], pe[MAXN], dep[MAXN], w[MAXN];
int mn[MAXN], cnt[MAXN], g[MAXN];
vector<pii> adj[MAXN];
vector<int> ch[MAXN], fvec[MAXN], qr[MAXN], ev[MAXN];
pii evt[MAXN];

struct Info {
    ll p1, p2, H;             // top two g values, max h value
    pii best;                 // (f, endpoint following greedy max-f child)
    Info(): p1(0), p2(0), H(0), best(-1,-1) {}
    Info(ll _p1, ll _p2, ll _H, pii _best): p1(_p1), p2(_p2), H(_H), best(_best) {}
    Info operator+(const Info &o) const {
        return Info(max(p1,o.p1),
                max(p2,max(o.p2,min(p1,o.p1))),
                max(H,o.H),
                max(best,o.best));
    }
};

// Maintains monotone step function F_v(X) as breakpoints (X_i,d_i),
// X increasing, d strictly decreasing (first key is the answer f(v)).
struct Help {
    map<ll,ll> mp{{0,0}};
    void add(ll A, ll B) {
        auto it = mp.lower_bound(A);
        if (it != mp.begin() && prev(it)->second <= B) return;
        while (it != mp.end() && it->second >= B) it = mp.erase(it);
        mp.emplace_hint(it, A, B);
    }
    // Add the possibility that the last detonated node is inside this child v;
    // a,b = a[u],b[u], t = aggregate Info of all other children of u.
    void trans(ll a, ll b, Info t) {
        ll p1 = t.p1, p2 = t.p2, H = t.H;
        ll z = mp.rbegin()->second;
        ll c = a + p1;
        ll s = c + p2 - z;
        b -= z;
        auto it = prev(mp.end());
        while (it != mp.begin() && it->first >= prev(it)->second + b) --it;
        add(max({H, it->first, b + it->second}), z - c);
        it = mp.begin();
        while (next(it) != mp.end() && next(it)->first <= max(H, s + it->second)) ++it;
        ll x = it->first, y = it->second;
        mp.erase(mp.begin(), next(it));
        add(max(H, max(x, s + y)), y);
    }
    void merge(Help &o) {
        if (mp.size() < o.mp.size()) mp.swap(o.mp);
        ll z = mp.rbegin()->second - o.mp.rbegin()->second;
        for (const auto &kv : o.mp) add(kv.first, kv.second + z);
        o.mp.clear();
    }
};

static string output;
static FastInput in;
void solve() {
    in.readInt(n); in.readInt(q);
    for (int i = 1; i <= n; ++i) {
        in.readInt(a[i]); in.readInt(b[i]);
        ch[i].clear(); fvec[i].clear(); qr[i].clear();
        adj[i].clear(); ev[i].clear(); evt[i] = {0,0};
    }
    for (int i = 1, x, y; i < n; ++i) {
        in.readInt(x); in.readInt(y);
        adj[x].push_back({y,i});
        adj[y].push_back({x,i});
    }
    w[0] = 0;
    fill_n(w + 1, n, INT_MAX);

    vector<int> ord;
    auto root = [&](int s) {
        ord.clear();
        ord.push_back(s);
        pe[s] = dep[s] = 0;
        for (int i = 0; i < (int)ord.size(); ++i) {
            int u = ord[i];
            ch[u].clear();
            for (const auto &ed : adj[u]) {
                int v = ed.first, e = ed.second;
                if (e == pe[u]) continue;
                pe[v] = e;
                dep[v] = dep[u] + 1;
                ch[u].push_back(v);
                ord.push_back(v);
            }
        }
    };

    // Returns the endpoint of the chain obtained by greedily descending into
    // the child with maximum f(subtree). Also updates edge weights w.
    auto calc = [&](int s) {
        root(s);
        vector<Help> dp(n + 1);
        vector<Info> z(n + 1);
        for (int i = n - 1; i >= 0; --i) {
            int u = ord[i];
            int k = (int)ch[u].size();
            vector<Info> pre(k + 1);
            Info suf{};
            for (int j = 0; j < k; ++j) pre[j+1] = pre[j] + z[ch[u][j]];
            dp[u].trans(a[u], b[u], pre[k]); // u itself is last
            for (int j = k - 1; j >= 0; --j) {
                int v = ch[u][j];
                dp[v].trans(a[u], b[u], pre[j] + suf); // last is inside subtree v
                dp[u].merge(dp[v]);
                suf = suf + z[v];
            }
            ll p1 = pre[k].p1, p2 = pre[k].p2, H = pre[k].H;
            pii best = pre[k].best;
            ll p = min<ll>(b[u], (ll)a[u] + p1 + p2);
            int ff = (int)dp[u].mp.begin()->first;
            z[u] = Info(p, 0, max(p, H), pii(ff, k ? best.second : u));
            w[pe[u]] = min(w[pe[u]], ff);
        }
        return z[s].best.second;
    };

    // Two passes along the greedy max-f chain suffice for all edge sides.
    calc(calc(1));

    // Root the tree arbitrarily, then order edges by decreasing weight.
    // Stable sort keeps parent before child on equal weights, so prefixes are connected.
    auto cmp = [&](int u, int v) { return w[pe[u]] > w[pe[v]]; };
    root(*min_element(ord.begin(), ord.end(), cmp));
    stable_sort(ord.begin() + 1, ord.end(), cmp);
    ord.push_back(ord[0]); // dummy: weight w[0]=0 for answering after all edges

    // Offline long-chain / height merge on the original tree.
    // fvec[u] stores earliest addition times by depth; merging produces
    // correction events for dynamic longest-chain decomposition.
    for (int i = n; i--; ) {
        int u = ord[i];
        auto &x = fvec[u];
        for (int v : ch[u]) {
            auto &y = fvec[v];
            if (x.size() < y.size()) x.swap(y);
            for (int d = 1; d <= (int)y.size(); ++d) {
                int &aa = *(x.end() - d);
                int bb = *(y.end() - d);
                evt[max(aa, bb)] = {d, d - dep[u]};
                aa = min(aa, bb);
            }
        }
        x.push_back(i);
    }

    int D = 0;
    for (int i = 0; i < n; ++i) mn[i] = cnt[i] = g[i] = 0;
    for (int i = 1; i < n; ++i) {
        int d = evt[i].first, x = evt[i].second;
        if (x > 0 && (!mn[x] || d < mn[x])) swap(d, mn[x]);
        if (!d) d = ++D;
        ev[++cnt[d]].push_back(i);
    }

    vector<int> ans(q);
    for (int i = 0; i < q; ++i) {
        long long W, R;
        in.readInt(W); in.readInt(R);
        int k = (int)min<long long>(n, R + 1);
        qr[k].push_back(i);
        ans[i] = (W > INT_MAX ? INT_MAX : (int)W);
    }

    // For each number k=r+1 of top chains, process events and binary-lift on
    // cost(t)=2t - saved(t) <= W to find largest feasible edge prefix t.
    for (int k = 1; k <= n; ++k) {
        for (int i : ev[k])
            for (int j = i; j < n; j += j & -j) ++g[j];
        for (int id : qr[k]) {
            long long W = ans[id];
            int p = 0;
            for (int j = (1 << 17); j > 0; j >>= 1) {
                if (p + j < n && 2LL * j - g[p + j] <= W) {
                    W -= 2LL * j - g[p + j];
                    p += j;
                }
            }
            ans[id] = w[pe[ord[p + 1]]];
        }
    }
    for (int i = 0; i < q; ++i) {
        appendInt(output, ans[i]);
        output.push_back(i + 1 == q ? '\n' : ' ');
    }
}

int main() {
    FILE *fp = fopen("bomb.in", "r");
    if (fp) {
        fclose(fp);
        freopen("bomb.in", "r", stdin);
        freopen("bomb.out", "w", stdout);
    }
    int c, t;
    if (!in.readInt(c) || !in.readInt(t)) return 0;
    output.reserve(12000000);
    while (t--) solve();
    fwrite(output.data(), 1, output.size(), stdout);
    return 0;
}

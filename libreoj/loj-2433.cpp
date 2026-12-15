#include <bits/stdc++.h>
using namespace std;
static const int MOD = 998244353;

long long modpow(long long a, long long e) {
    long long r = 1;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

struct RType {
    vector<int> ch;
    vector<int> nonleaf;
    int sz, lf, p;
    long long same;
    string ukey;
};

vector<RType> types(1);
vector<long long> facv, invfacv;

long long combv(int n, int r) {
    if (r < 0 || r > n || n < 0) return 0;
    return facv[n] * invfacv[r] % MOD * invfacv[n - r] % MOD;
}

void genRec(int target, int rem, int minId, int limit, vector<int>& chosen) {
    if (rem == 0) {
        RType t;
        t.ch = chosen;
        int s = 1;
        for (int id : chosen) s += types[id].sz;
        t.sz = s;
        t.lf = 0;
        t.p = 0;
        t.same = 1;
        for (size_t i = 0; i < chosen.size();) {
            int id = chosen[i];
            size_t j = i;
            while (j < chosen.size() && chosen[j] == id) j++;
            int mult = (int)(j - i);
            if (id == 1) t.lf += mult;
            else {
                for (int rep = 0; rep < mult; rep++) t.nonleaf.push_back(id);
            }
            t.same = t.same * invfacv[mult] % MOD;
            i = j;
        }
        t.same = t.same * 1 % MOD;
        t.p = (int)t.nonleaf.size();
        if (chosen.empty()) t.same = 1;
        types.push_back(t);
        return;
    }
    for (int id = minId; id <= limit; id++) {
        int s = types[id].sz;
        if (s > rem) break;
        chosen.push_back(id);
        genRec(target, rem - s, id, limit, chosen);
        chosen.pop_back();
    }
}

string rootString(const vector<vector<int> >& adj, int u, int par) {
    vector<string> subs;
    for (size_t i = 0; i < adj[u].size(); i++) {
        int v = adj[u][i];
        if (v == par) continue;
        subs.push_back(rootString(adj, v, u));
    }
    sort(subs.begin(), subs.end());
    string res = "(";
    for (size_t i = 0; i < subs.size(); i++) res += subs[i];
    res += ")";
    return res;
}

string unrootedKey(const vector<vector<int> >& adj) {
    int n = (int)adj.size();
    string pre = to_string(n) + "#";
    if (n == 1) return pre + "1()";
    vector<int> deg(n);
    vector<char> removed(n, 0);
    vector<int> leaves;
    for (int i = 0; i < n; i++) {
        deg[i] = (int)adj[i].size();
        if (deg[i] <= 1) leaves.push_back(i);
    }
    int remaining = n;
    while (remaining > 2) {
        vector<int> nl;
        for (size_t i = 0; i < leaves.size(); i++) {
            int u = leaves[i];
            if (removed[u]) continue;
            removed[u] = 1;
            remaining--;
            for (size_t t = 0; t < adj[u].size(); t++) {
                int v = adj[u][t];
                if (removed[v]) continue;
                deg[v]--;
                if (deg[v] == 1) nl.push_back(v);
            }
        }
        leaves = nl;
    }
    vector<int> centers;
    for (int i = 0; i < n; i++) if (!removed[i]) centers.push_back(i);
    if (centers.size() == 1) {
        return pre + "1" + rootString(adj, centers[0], -1);
    }
    int a = centers[0], b = centers[1];
    string sa = rootString(adj, a, b);
    string sb = rootString(adj, b, a);
    if (sa > sb) swap(sa, sb);
    return pre + "2" + sa + "|" + sb;
}

int buildTree(int id, vector<vector<int> >& adj) {
    int u = (int)adj.size();
    adj.push_back(vector<int>());
    for (size_t i = 0; i < types[id].ch.size(); i++) {
        int c = types[id].ch[i];
        int v = buildTree(c, adj);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    return u;
}

long long calc234(const vector<vector<int> >& adj, int k) {
    int n = (int)adj.size();
    if (k == 0) return n % MOD;
    if (n == 0) return 0;
    vector<int> deg(n);
    long long sumdeg = 0;
    for (int i = 0; i < n; i++) { deg[i] = (int)adj[i].size(); sumdeg += deg[i]; }
    if (k == 1) return (sumdeg / 2) % MOD;
    long long r = 0;
    if (k == 2) {
        for (int i = 0; i < n; i++) {
            long long d = deg[i];
            r = (r + d * (d - 1) % MOD * ((MOD + 1) / 2)) % MOD;
        }
        return r;
    }
    if (k == 3) {
        for (int u = 0; u < n; u++) {
            for (size_t t = 0; t < adj[u].size(); t++) {
                int v = adj[u][t];
                if (u < v) {
                    long long a = deg[u] - 1, b = deg[v] - 1;
                    r = (r + a * b) % MOD;
                }
            }
        }
        for (int i = 0; i < n; i++) {
            long long d = deg[i];
            r = (r + d * (d - 1) % MOD * (d - 2) % MOD * ((MOD + 1) / 2)) % MOD;
        }
        return (r % MOD + MOD) % MOD;
    }
    // k == 4
    const long long inv2 = (MOD + 1) / 2;
    for (int u = 0; u < n; u++) {
        long long d2 = 0;
        for (size_t t = 0; t < adj[u].size(); t++) {
            int v = adj[u][t];
            long long d1 = (long long)deg[u] + deg[v] - 2;
            d2 += d1 - 1;
        }
        d2 %= MOD;
        r = (r + d2 * d2) % MOD;
    }
    r = r * inv2 % MOD;
    for (int u = 0; u < n; u++) {
        for (size_t t = 0; t < adj[u].size(); t++) {
            int v = adj[u][t];
            if (u < v) {
                long long d1 = (long long)deg[u] + deg[v] - 2;
                long long x = (d1 - 1) % MOD;
                r = (r - x * x) % MOD;
            }
        }
    }
    for (int u = 0; u < n; u++) {
        for (size_t t = 0; t < adj[u].size(); t++) {
            int v = adj[u][t];
            if (u < v) {
                long long d1 = (long long)deg[u] + deg[v] - 2;
                long long x = d1 % MOD;
                r = (r + x * ((d1 - 1) % MOD) % MOD * ((d1 - 2) % MOD) % MOD * inv2) % MOD;
            }
        }
    }
    return (r % MOD + MOD) % MOD;
}

vector<vector<int> > lineGraph(const vector<vector<int> >& adj) {
    int n = (int)adj.size();
    long long tot = 0;
    for (int i = 0; i < n; i++) tot += adj[i].size();
    int m = (int)(tot / 2);
    if (m == 0) return vector<vector<int> >();
    vector<int> eu(m), ev(m);
    vector<vector<int> > inc(n);
    int eid = 0;
    for (int u = 0; u < n; u++) {
        for (size_t t = 0; t < adj[u].size(); t++) {
            int v = adj[u][t];
            if (u < v) {
                eu[eid] = u; ev[eid] = v;
                inc[u].push_back(eid);
                inc[v].push_back(eid);
                eid++;
            }
        }
    }
    vector<vector<int> > nxt(m);
    for (int e = 0; e < m; e++) {
        int reserveDeg = (int)adj[eu[e]].size() + (int)adj[ev[e]].size() - 2;
        if (reserveDeg > 0) nxt[e].reserve(reserveDeg);
    }
    for (int u = 0; u < n; u++) {
        const vector<int>& L = inc[u];
        int sz = (int)L.size();
        for (int i = 0; i < sz; i++) {
            int a = L[i];
            for (int j = i + 1; j < sz; j++) {
                int b = L[j];
                nxt[a].push_back(b);
                nxt[b].push_back(a);
            }
        }
    }
    return nxt;
}

long long calcTotal(const vector<vector<int> >& treeAdj, int k) {
    if (k <= 4) return calc234(treeAdj, k);
    vector<vector<int> > a = treeAdj;
    for (int it = 0; it < k - 4; it++) {
        a = lineGraph(a);
        if (a.empty()) return 0;
    }
    return calc234(a, 4);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    if (!(cin >> n >> k)) return 0;
    vector<vector<int> > adj(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    int maxv = k + 1;
    int maxFac = max(n + 5, 64);
    facv.assign(maxFac, 1);
    invfacv.assign(maxFac, 1);
    for (int i = 1; i < maxFac; i++) facv[i] = facv[i - 1] * i % MOD;
    invfacv[maxFac - 1] = modpow(facv[maxFac - 1], MOD - 2);
    for (int i = maxFac - 1; i > 0; i--) invfacv[i - 1] = invfacv[i] * i % MOD;

    // Rooted tree type 1: single leaf.
    {
        RType leaf;
        leaf.sz = 1; leaf.lf = 0; leaf.p = 0; leaf.same = 1;
        types.push_back(leaf);
    }
    for (int s = 2; s <= maxv; s++) {
        int limit = (int)types.size() - 1;
        vector<int> chosen;
        genRec(s, s - 1, 1, limit, chosen);
    }
    int cntt = (int)types.size() - 1;
    // Compute canonical unrooted keys.
    for (int j = 1; j <= cntt; j++) {
        vector<vector<int> > sadj;
        buildTree(j, sadj);
        types[j].ukey = unrootedKey(sadj);
    }

    map<string, int> wcache;
    vector<int> wval(cntt + 1, 0);
    for (int j = 1; j <= cntt; j++) {
        const string& key = types[j].ukey;
        map<string, int>::iterator it = wcache.find(key);
        if (it == wcache.end()) {
            vector<vector<int> > sadj;
            buildTree(j, sadj);
            int m = (int)sadj.size();
            long long total = calcTotal(sadj, k);
            long long sub = 0;
            int full = (1 << m) - 1;
            for (int mask = 1; mask < full; mask++) {
                int vc = 0;
                for (int uu = 0; uu < m; uu++) if ((mask >> uu) & 1) vc++;
                int ec = 0;
                for (int u = 0; u < m; u++) {
                    if (!((mask >> u) & 1)) continue;
                    for (size_t t = 0; t < sadj[u].size(); t++) {
                        int v = sadj[u][t];
                        if (v > u && ((mask >> v) & 1)) ec++;
                    }
                }
                if (ec != vc - 1) continue;
                // connected induced tree on mask
                vector<int> id(m, -1);
                int nn = 0;
                for (int u = 0; u < m; u++) if ((mask >> u) & 1) id[u] = nn++;
                vector<vector<int> > subadj(nn);
                for (int u = 0; u < m; u++) {
                    if (id[u] < 0) continue;
                    for (size_t t = 0; t < sadj[u].size(); t++) {
                        int v = sadj[u][t];
                        if (v > u && id[v] >= 0) {
                            subadj[id[u]].push_back(id[v]);
                            subadj[id[v]].push_back(id[u]);
                        }
                    }
                }
                string sk = unrootedKey(subadj);
                map<string, int>::iterator sit = wcache.find(sk);
                if (sit != wcache.end()) sub += sit->second;
            }
            long long w = ((total - sub) % MOD + MOD) % MOD;
            wcache[key] = (int)w;
            it = wcache.find(key);
        }
        wval[j] = it->second;
    }

    // DP over input tree rooted at 0: f[x][j] = embeddings of rooted type j rooted at x
    vector<int> par(n, -1), order;
    order.reserve(n);
    order.push_back(0);
    par[0] = -2;
    for (size_t i = 0; i < order.size(); i++) {
        int u = order[i];
        for (size_t t = 0; t < adj[u].size(); t++) {
            int v = adj[u][t];
            if (v == par[u]) continue;
            par[v] = u;
            order.push_back(v);
        }
    }
    vector<vector<int> > f(n, vector<int>(cntt + 1, 0));
    vector<long long> tsum(cntt + 1, 0);
    for (int oi = n - 1; oi >= 0; oi--) {
        int x = order[oi];
        vector<int> childs;
        for (size_t t = 0; t < adj[x].size(); t++) {
            int v = adj[x][t];
            if (v != par[x]) childs.push_back(v);
        }
        int d = (int)childs.size();
        for (int j = 1; j <= cntt; j++) {
            const RType& tp = types[j];
            if ((int)tp.ch.size() > d) { f[x][j] = 0; continue; }
            int p = tp.p;
            if (p > d) { f[x][j] = 0; continue; }
            int full = (1 << p) - 1;
            long long g[16];
            for (int m = 0; m <= full; m++) g[m] = 0;
            g[0] = 1;
            for (size_t ci = 0; ci < childs.size(); ci++) {
                int y = childs[ci];
                for (int mask = full; mask >= 0; mask--) {
                    long long gv = g[mask];
                    if (!gv) continue;
                    for (int b = 0; b < p; b++) {
                        if (mask & (1 << b)) continue;
                        int id = tp.nonleaf[b];
                        g[mask | (1 << b)] = (g[mask | (1 << b)] + gv * f[y][id]) % MOD;
                    }
                }
            }
            long long ways = g[full];
            int needLeaf = tp.lf;
            if (needLeaf > d - p) ways = 0;
            else {
                ways = ways * combv(d - p, needLeaf) % MOD * facv[needLeaf] % MOD * tp.same % MOD;
            }
            f[x][j] = (int)ways;
            tsum[j] += ways;
            if (tsum[j] >= MOD) tsum[j] -= MOD;
        }
    }
    long long ans = 0;
    for (int j = 1; j <= cntt; j++) {
        ans = (ans + (long long)wval[j] * (tsum[j] % MOD)) % MOD;
    }
    cout << ans % MOD << "\n";
    return 0;
}

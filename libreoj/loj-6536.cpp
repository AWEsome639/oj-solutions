#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;
const int MOD = 1000000007;
const int MAXN = 505;
const ll INV2 = (MOD + 1) / 2;

int n;
ll fact_[MAXN], invfact_[MAXN];
ll modpow(ll a, ll e) { ll r = 1; while (e) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; } return r; }

typedef vector<int> Poly;

Poly multiply(const Poly &a, const Poly &b) {
    int na = (int)a.size(), nb = (int)b.size();
    if (na == 0 || nb == 0) return Poly();
    Poly c(na + nb - 1, 0);
    vector<i128> acc(na + nb - 1, 0);
    for (int i = 0; i < na; i++) {
        if (a[i] == 0) continue;
        ll ai = a[i];
        for (int j = 0; j < nb; j++) {
            if (b[j] == 0) continue;
            acc[i + j] += (ll)(ai * b[j]);
        }
    }
    for (int k = 0; k < na + nb - 1; k++) c[k] = (int)(acc[k] % MOD);
    return c;
}

// A: normalized polynomial of component rooted at its root, size s (degree s-1)
// Returns B of length s+1, the transformed message sent to the parent.
Poly transformB(const Poly &A, int s) {
    Poly dp(s), pref(s + 1, 0), B(s + 1, 0);
    for (int i = 0; i < s; i++) {
        ll d = (ll)A[i] * fact_[i] % MOD * fact_[s - 1 - i] % MOD;
        dp[i] = (int)d;
        pref[i + 1] = (int)((pref[i] + d) % MOD);
    }
    for (int j = 0; j <= s; j++) {
        ll g;
        if (j < s) {
            g = (INV2 * pref[j] + (ll)(s - j) * dp[j]) % MOD;
        } else {
            g = INV2 * pref[s] % MOD;
        }
        B[j] = (int)(g * invfact_[j] % MOD * invfact_[s - j] % MOD);
    }
    return B;
}

struct Adj { int to; int outId; int inId; };

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> n)) return 0;
    vector<vector<Adj> > adj(n + 1);
    int edgeCnt = n - 1;
    vector<int> eu(edgeCnt), ev(edgeCnt);
    for (int i = 0; i < edgeCnt; i++) {
        int u, v; cin >> u >> v;
        eu[i] = u; ev[i] = v;
        // message direction ids: 2*i = u->v, 2*i+1 = v->u
        adj[u].push_back(Adj{v, 2 * i, 2 * i + 1});
        adj[v].push_back(Adj{u, 2 * i + 1, 2 * i});
    }
    fact_[0] = 1;
    for (int i = 1; i <= n; i++) fact_[i] = fact_[i - 1] * i % MOD;
    invfact_[n] = modpow(fact_[n], MOD - 2);
    for (int i = n - 1; i >= 0; i--) invfact_[i] = invfact_[i + 1] * (i + 1) % MOD;

    // root tree at 1
    vector<int> parent(n + 1, 0), order;
    order.reserve(n);
    order.push_back(1);
    for (size_t qi = 0; qi < order.size(); qi++) {
        int u = order[qi];
        for (size_t k = 0; k < adj[u].size(); k++) {
            int v = adj[u][k].to;
            if (v == parent[u]) continue;
            parent[v] = u;
            order.push_back(v);
        }
    }
    vector<int> sz(n + 1, 1);
    vector<Poly> msg(2 * edgeCnt);
    // bottom-up
    for (int oi = n - 1; oi >= 0; oi--) {
        int u = order[oi];
        Poly A(1, 1);
        int s = 1;
        for (size_t k = 0; k < adj[u].size(); k++) {
            int v = adj[u][k].to;
            if (v == parent[u]) continue;
            // message v -> u has id inId
            const Poly &childMsg = msg[adj[u][k].inId];
            A = multiply(A, childMsg);
            s += sz[v];
        }
        sz[u] = s;
        if (u != 1) {
            // find adjacency entry to parent
            int toParentId = -1;
            for (size_t k = 0; k < adj[u].size(); k++) if (adj[u][k].to == parent[u]) { toParentId = adj[u][k].outId; break; }
            msg[toParentId] = transformB(A, s);
        }
    }
    vector<int> ans(n + 1, 0);
    // top-down
    for (size_t oi = 0; oi < order.size(); oi++) {
        int u = order[oi];
        int d = (int)adj[u].size();
        vector<Poly> incoming(d);
        for (int k = 0; k < d; k++) incoming[k] = msg[adj[u][k].inId];
        vector<Poly> pref(d + 1), suff(d + 1);
        pref[0] = Poly(1, 1);
        for (int k = 0; k < d; k++) pref[k + 1] = multiply(pref[k], incoming[k]);
        suff[d] = Poly(1, 1);
        for (int k = d - 1; k >= 0; k--) suff[k] = multiply(incoming[k], suff[k + 1]);
        // answer for root u: coefficient of degree n-1 = pref[d].back() (length n)
        ans[u] = pref[d][n - 1];
        for (int k = 0; k < d; k++) {
            int v = adj[u][k].to;
            if (v == parent[u]) continue;
            Poly excl = multiply(pref[k], suff[k + 1]);
            int s = n - sz[v];
            msg[adj[u][k].outId] = transformB(excl, s);
        }
    }
    for (int u = 1; u <= n; u++) {
        if (u > 1) printf(" ");
        printf("%d", ans[u]);
    }
    printf("\n");
    return 0;
}

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll NEG = -(1LL << 60);

inline ll addv(ll x, ll y) {
    if (x <= NEG / 2 || y <= NEG / 2) return NEG;
    return x + y;
}

struct Mat {
    ll a00, a01, a10, a11;
};

Mat identityMat() {
    return {0, NEG, NEG, 0};
}

Mat combine(const Mat &A, const Mat &B) {
    Mat C;
    C.a00 = max(addv(A.a00, B.a00), addv(A.a01, B.a10));
    C.a01 = max(addv(A.a00, B.a01), addv(A.a01, B.a11));
    C.a10 = max(addv(A.a10, B.a00), addv(A.a11, B.a10));
    C.a11 = max(addv(A.a10, B.a01), addv(A.a11, B.a11));
    return C;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<ll> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    vector<vector<int>> adj(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> parent(n + 1, 0), sz(n + 1, 0), heavy(n + 1, 0);
    vector<int> order;
    order.reserve(n);
    vector<int> st;
    st.reserve(n);
    st.push_back(1);
    parent[1] = 0;

    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        order.push_back(u);
        for (int v : adj[u]) {
            if (v == parent[u]) continue;
            parent[v] = u;
            st.push_back(v);
        }
    }

    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        sz[u] = 1;
        int best = 0;
        int bestSize = 0;
        for (int v : adj[u]) {
            if (parent[v] == u) {
                sz[u] += sz[v];
                if (sz[v] > bestSize) {
                    bestSize = sz[v];
                    best = v;
                }
            }
        }
        heavy[u] = best;
    }

    vector<ll> dp0(n + 1, 0), dp1(n + 1, 0);
    vector<ll> g0(n + 1, 0), g1(n + 1, 0);

    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        ll s0 = 0;
        ll s1 = a[u];
        for (int v : adj[u]) {
            if (parent[v] == u) {
                s0 += max(dp0[v], dp1[v]);
                s1 += dp0[v];
            }
        }
        dp0[u] = s0;
        dp1[u] = s1;
    }

    for (int u = 1; u <= n; ++u) {
        int h = heavy[u];
        if (h != 0) {
            g0[u] = dp0[u] - max(dp0[h], dp1[h]);
            g1[u] = dp1[u] - dp0[h];
        } else {
            g0[u] = dp0[u];
            g1[u] = dp1[u];
        }
    }

    vector<int> top(n + 1, 0), pos(n + 1, 0), tail(n + 1, 0);
    int cur = 0;
    st.clear();
    st.push_back(1);

    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        int x = u;
        int last = u;
        while (x != 0) {
            top[x] = u;
            pos[x] = cur;
            ++cur;
            last = x;

            int h = heavy[x];
            for (int v : adj[x]) {
                if (parent[v] == x && v != h) {
                    st.push_back(v);
                }
            }
            x = h;
        }
        tail[u] = last;
    }

    int base = 1;
    while (base < n) base <<= 1;
    vector<Mat> seg(2 * base, identityMat());

    for (int u = 1; u <= n; ++u) {
        seg[base + pos[u]] = {g0[u], g0[u], g1[u], NEG};
    }
    for (int i = base - 1; i >= 1; --i) {
        seg[i] = combine(seg[i << 1], seg[i << 1 | 1]);
    }

    auto updatePoint = [&](int p, const Mat &val) {
        int i = base + p;
        seg[i] = val;
        for (i >>= 1; i >= 1; i >>= 1) {
            seg[i] = combine(seg[i << 1], seg[i << 1 | 1]);
        }
    };

    auto queryRange = [&](int l, int r) {
        Mat L = identityMat();
        Mat R = identityMat();
        l += base;
        r += base;
        while (l < r) {
            if (l & 1) L = combine(L, seg[l++]);
            if (r & 1) R = combine(seg[--r], R);
            l >>= 1;
            r >>= 1;
        }
        return combine(L, R);
    };

    for (int qi = 0; qi < m; ++qi) {
        int x;
        ll y;
        cin >> x >> y;

        ll delta = y - a[x];
        a[x] = y;
        g1[x] += delta;
        updatePoint(pos[x], {g0[x], g0[x], g1[x], NEG});

        int u = x;
        while (u != 0) {
            int t = top[u];
            Mat pmat = queryRange(pos[t], pos[tail[t]] + 1);

            ll n0 = max(pmat.a00, pmat.a01);
            ll n1 = max(pmat.a10, pmat.a11);
            ll old0 = dp0[t];
            ll old1 = dp1[t];

            dp0[t] = n0;
            dp1[t] = n1;

            int p = parent[t];
            if (p == 0) break;

            g0[p] += max(n0, n1) - max(old0, old1);
            g1[p] += n0 - old0;
            updatePoint(pos[p], {g0[p], g0[p], g1[p], NEG});
            u = p;
        }

        cout << max(dp0[1], dp1[1]) << '\n';
    }

    return 0;
}

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll INF = (ll)4e18;
const int MAXX = 1000000;

struct Flight { int u, v, s, e; };

struct Node { int lc, rc; ll a, b; };
vector<Node> tr;

int newNode(ll a, ll b) { tr.push_back({0, 0, a, b}); return (int)tr.size() - 1; }

// 返回该子树的根下标；全程用下标访问 tr，递归返回后重新用 tr[nd] 取节点，
// 避免 push_back 扩容使 int& 悬空。
int insertLine(int nd, int l, int r, ll a, ll b) {
    if (!nd) return newNode(a, b);
    int mid = (l + r) / 2;
    ll cur = tr[nd].a * mid + tr[nd].b;
    ll nw = a * mid + b;
    if (nw < cur) { swap(tr[nd].a, a); swap(tr[nd].b, b); }
    if (l == r) return nd;
    ll fl = tr[nd].a * l + tr[nd].b, nwl = a * l + b;
    ll fr = tr[nd].a * r + tr[nd].b, nwr = a * r + b;
    if (nwl < fl) {
        int ch = insertLine(tr[nd].lc, l, mid, a, b);
        tr[nd].lc = ch;
    } else if (nwr < fr) {
        int ch = insertLine(tr[nd].rc, mid + 1, r, a, b);
        tr[nd].rc = ch;
    }
    return nd;
}

ll query(int nd, int l, int r, ll x) {
    if (!nd) return INF;
    ll res = tr[nd].a * x + tr[nd].b;
    if (l == r) return res;
    int mid = (l + r) / 2;
    if (x <= mid) res = min(res, query(tr[nd].lc, l, mid, x));
    else res = min(res, query(tr[nd].rc, mid + 1, r, x));
    return res;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<Flight> f(m);
    for (int i = 0; i < m; i++) {
        scanf("%d %d %d %d", &f[i].u, &f[i].v, &f[i].s, &f[i].e);
    }
    sort(f.begin(), f.end(), [](const Flight &x, const Flight &y) { return x.s < y.s; });
    tr.reserve((size_t)m + 5);
    tr.push_back({0, 0, 0, 0}); // 0 号作为空节点哨兵

    vector<int> root(n + 1, 0);
    vector<ll> dp(m, 0);
    root[1] = insertLine(0, 0, MAXX, 0, 0);

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> heap;
    ll ans = INF;

    for (int i = 0; i < m; i++) {
        while (!heap.empty() && heap.top().first <= f[i].s) {
            int j = heap.top().second; heap.pop();
            root[f[j].v] = insertLine(root[f[j].v], 0, MAXX, -2LL * f[j].e, dp[j] + (ll)f[j].e * f[j].e);
        }
        ll best = query(root[f[i].u], 0, MAXX, f[i].s);
        if (best >= INF) { dp[i] = INF; continue; }
        dp[i] = best + (ll)f[i].s * f[i].s;
        heap.push({f[i].e, i});
        if (f[i].v == n) ans = min(ans, dp[i]);
    }
    printf("%lld\n", ans == INF ? -1 : ans);
    return 0;
}
// Time: O(m log MAXX), Memory: O(n + m)

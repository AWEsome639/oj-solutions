#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int n;
ll s;
vector<ll> T, C, ST, SC, dp;
vector<ll> xs;

struct Line {
    ll m, b;
    Line(ll m = 0, ll b = 0) : m(m), b(b) {}
    ll eval(ll x) const { return m * x + b; }
};

struct LiChao {
    int lo, hi;
    vector<Line> tree;
    vector<bool> has;
    LiChao(int l, int r) : lo(l), hi(r) {
        tree.assign(4 * (r - l + 2), Line());
        has.assign(4 * (r - l + 2), false);
    }
    void insert(int node, int l, int r, Line nw) {
        if (!has[node]) { tree[node] = nw; has[node] = true; return; }
        int mid = (l + r) / 2;
        bool left = nw.eval(xs[l]) < tree[node].eval(xs[l]);
        bool midd = nw.eval(xs[mid]) < tree[node].eval(xs[mid]);
        bool right = nw.eval(xs[r]) < tree[node].eval(xs[r]);
        if (midd) swap(tree[node], nw);
        if (l == r) return;
        if (left != midd) insert(node * 2, l, mid, nw);
        else if (right != midd) insert(node * 2 + 1, mid + 1, r, nw);
    }
    ll query(int node, int l, int r, int idx) {
        ll ans = LLONG_MAX;
        if (has[node]) ans = tree[node].eval(xs[idx]);
        if (l == r) return ans;
        int mid = (l + r) / 2;
        if (idx <= mid) ans = min(ans, query(node * 2, l, mid, idx));
        else ans = min(ans, query(node * 2 + 1, mid + 1, r, idx));
        return ans;
    }
    void insert(Line nw) { insert(1, lo, hi, nw); }
    ll query(int idx) { return query(1, lo, hi, idx); }
};

int main() {
    scanf("%d %lld", &n, &s);
    T.resize(n + 1); C.resize(n + 1);
    ST.assign(n + 1, 0); SC.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        scanf("%lld %lld", &T[i], &C[i]);
        ST[i] = ST[i - 1] + T[i];
        SC[i] = SC[i - 1] + C[i];
    }
    xs = ST;
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    dp.assign(n + 1, LLONG_MAX);
    dp[0] = 0;
    LiChao lc(0, (int)xs.size() - 1);
    lc.insert(Line(-SC[0], dp[0] - s * SC[0]));
    for (int i = 1; i <= n; i++) {
        int idx = lower_bound(xs.begin(), xs.end(), ST[i]) - xs.begin();
        ll best = lc.query(idx);
        dp[i] = ST[i] * SC[i] + s * SC[n] + best;
        lc.insert(Line(-SC[i], dp[i] - s * SC[i]));
    }
    printf("%lld\n", dp[n]);
    return 0;
}
// Time: O(n log n), Memory: O(n)

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll M = 1000000007;
const ll INV2 = (M + 1) / 2;

int n, m;
vector<ll> a;

struct Node { ll sa, si, si2, lazy; };
vector<Node> tr;

ll sumI(ll l, ll r) { return (l + r) * (r - l + 1) / 2 % M; }
ll sumI2(ll l, ll r) {
    auto f = [](ll x) -> ll {
        if (x <= 0) return 0;
        return x % M * ((x + 1) % M) % M * ((2 * x + 1) % M) % M * 166666668LL % M;
    };
    return (f(r) - f(l - 1) + M) % M;
}

void apply(int p, int l, int r, ll d) {
    d %= M;
    tr[p].sa = (tr[p].sa + d * (r - l + 1)) % M;
    tr[p].si = (tr[p].si + d * sumI(l, r)) % M;
    tr[p].si2 = (tr[p].si2 + d * sumI2(l, r)) % M;
    tr[p].lazy = (tr[p].lazy + d) % M;
}

void pushDown(int p, int l, int r) {
    if (tr[p].lazy == 0) return;
    int mid = (l + r) / 2;
    apply(p * 2, l, mid, tr[p].lazy);
    apply(p * 2 + 1, mid + 1, r, tr[p].lazy);
    tr[p].lazy = 0;
}

void build(int p, int l, int r) {
    tr[p].lazy = 0;
    if (l == r) {
        tr[p].sa = a[l] % M;
        tr[p].si = a[l] % M * l % M;
        tr[p].si2 = a[l] % M * l % M * l % M;
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    tr[p].sa = (tr[p * 2].sa + tr[p * 2 + 1].sa) % M;
    tr[p].si = (tr[p * 2].si + tr[p * 2 + 1].si) % M;
    tr[p].si2 = (tr[p * 2].si2 + tr[p * 2 + 1].si2) % M;
}

void update(int p, int l, int r, int ql, int qr, ll d) {
    if (ql <= l && r <= qr) { apply(p, l, r, d); return; }
    pushDown(p, l, r);
    int mid = (l + r) / 2;
    if (ql <= mid) update(p * 2, l, mid, ql, qr, d);
    if (qr > mid) update(p * 2 + 1, mid + 1, r, ql, qr, d);
    tr[p].sa = (tr[p * 2].sa + tr[p * 2 + 1].sa) % M;
    tr[p].si = (tr[p * 2].si + tr[p * 2 + 1].si) % M;
    tr[p].si2 = (tr[p * 2].si2 + tr[p * 2 + 1].si2) % M;
}

struct Agg { ll sa, si, si2; };
Agg query(int p, int l, int r, int ql, int qr) {
    if (ql > qr) return {0, 0, 0};
    if (ql <= l && r <= qr) return {tr[p].sa, tr[p].si, tr[p].si2};
    pushDown(p, l, r);
    int mid = (l + r) / 2;
    Agg L = {0, 0, 0}, R = {0, 0, 0};
    if (ql <= mid) L = query(p * 2, l, mid, ql, qr);
    if (qr > mid) R = query(p * 2 + 1, mid + 1, r, ql, qr);
    return {(L.sa + R.sa) % M, (L.si + R.si) % M, (L.si2 + R.si2) % M};
}

ll T(ll s) { return (s + 1) % M * (s + 2) % M * INV2 % M; }
ll P(ll z) { return z % M * (z + 1) % M * INV2 % M; }

ll contribution(int s) {
    if (s < 0) return 0;
    Agg all = query(1, 1, n, 1, n);
    ll res = T(s) * all.sa % M;
    int le = min((ll)n, (ll)s);
    if (le >= 1) {
        Agg pr = query(1, 1, n, 1, le);
        ll A = s + 1;
        ll left = (pr.si2 - (2 * A + 1) % M * pr.si % M + M) % M;
        left = (left + A % M * ((A + 1) % M) % M * pr.sa) % M;
        left = left * INV2 % M;
        res = (res - left + M) % M;
    }
    int rs = n - s + 1;
    if (rs <= n) {
        Agg sf = query(1, 1, n, rs, n);
        ll t = n - s;
        ll right = (sf.si2 - (2 * t - 1) % M * sf.si % M + M) % M;
        right = (right + t % M * ((t - 1 + M) % M) % M * sf.sa) % M;
        right = right * INV2 % M;
        res = (res - right + M) % M;
    }
    return res;
}

int main() {
    scanf("%d %d", &n, &m);
    a.resize(n + 1);
    for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);
    tr.resize(4 * n + 5);
    build(1, 1, n);
    while (m--) {
        int op;
        scanf("%d", &op);
        if (op == 1) {
            int u, v; ll d;
            scanf("%d %d %lld", &u, &v, &d);
            if (u > v) swap(u, v);
            update(1, 1, n, u, v, d);
        } else {
            int l, r;
            scanf("%d %d", &l, &r);
            ll ans = (contribution(r - 1) - contribution(l - 2) + M) % M;
            printf("%lld\n", ans);
        }
    }
    return 0;
}
// Time: O((n+m) log n), Memory: O(n)

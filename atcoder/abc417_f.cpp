#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 998244353;

static ll pw(ll a, ll b) { ll r = 1; a %= MOD; while (b) { if (b & 1) r = r * a % MOD; a = a * a % MOD; b >>= 1; } return r; }

static int N;
static ll sumv[1200005], lazy[1200005];
static bool haslazy[1200005];

static void build(int node, int l, int r, vector<ll>& a) {
    haslazy[node] = false;
    lazy[node] = 0;
    if (l == r) { sumv[node] = a[l]; return; }
    int m = (l + r) >> 1;
    build(node << 1, l, m, a);
    build(node << 1 | 1, m + 1, r, a);
    sumv[node] = (sumv[node << 1] + sumv[node << 1 | 1]) % MOD;
}

static void apply(int node, int l, int r, ll v) {
    sumv[node] = v % MOD * ((r - l + 1) % MOD) % MOD;
    lazy[node] = v % MOD;
    haslazy[node] = true;
}

static void push(int node, int l, int r) {
    if (!haslazy[node]) return;
    int m = (l + r) >> 1;
    apply(node << 1, l, m, lazy[node]);
    apply(node << 1 | 1, m + 1, r, lazy[node]);
    haslazy[node] = false;
}

static void update(int node, int l, int r, int ql, int qr, ll v) {
    if (qr < l || r < ql) return;
    if (ql <= l && r <= qr) { apply(node, l, r, v); return; }
    push(node, l, r);
    int m = (l + r) >> 1;
    update(node << 1, l, m, ql, qr, v);
    update(node << 1 | 1, m + 1, r, ql, qr, v);
    sumv[node] = (sumv[node << 1] + sumv[node << 1 | 1]) % MOD;
}

static ll query(int node, int l, int r, int ql, int qr) {
    if (qr < l || r < ql) return 0;
    if (ql <= l && r <= qr) return sumv[node];
    push(node, l, r);
    int m = (l + r) >> 1;
    return (query(node << 1, l, m, ql, qr) + query(node << 1 | 1, m + 1, r, ql, qr)) % MOD;
}

int main() {
    int M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    vector<ll> a(N + 1);
    for (int i = 1; i <= N; i++) scanf("%lld", &a[i]);
    build(1, 1, N, a);
    for (int i = 0; i < M; i++) {
        int L, R;
        scanf("%d %d", &L, &R);
        ll s = query(1, 1, N, L, R);
        ll k = (ll)(R - L + 1);
        ll v = s % MOD * pw(k, MOD - 2) % MOD;
        update(1, 1, N, L, R, v);
    }
    for (int i = 1; i <= N; i++) {
        printf("%lld%c", query(1, 1, N, i, i), i == N ? '\n' : ' ');
    }
    return 0;
}

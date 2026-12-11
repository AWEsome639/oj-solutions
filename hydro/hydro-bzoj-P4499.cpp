// BZOJ 4499 / Hydro bzoj-P4499 : Linear Functions
// Query asks for f_r(f_{r-1}(...f_l(x))) mod 1e9+7 with point updates.
// A segment tree node stores the composition of its interval in index order,
// i.e. the function F = f_R o f_{R-1} o ... o f_L, represented by (k,b).
// Combining a left part (kL,bL) and a right part (kR,bR) gives
//   k = kR*kL, b = kR*bL + bR  (mod MOD), because the right part is applied later.
// Complexity: O((n+m) log n) time, O(n) memory.
#include <cstdio>

typedef long long ll;

const int MAXN = 200005;
const ll MOD = 1000000007LL;

int n, m;
ll segK[4 * MAXN], segB[4 * MAXN];
ll baseK[MAXN], baseB[MAXN];

static inline void combine(ll kL, ll bL, ll kR, ll bR, ll &k, ll &b) {
    k = kR * kL % MOD;
    b = (kR * bL + bR) % MOD;
}

void build(int node, int l, int r) {
    if (l == r) {
        segK[node] = baseK[l];
        segB[node] = baseB[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(node << 1, l, mid);
    build(node << 1 | 1, mid + 1, r);
    combine(segK[node << 1], segB[node << 1],
            segK[node << 1 | 1], segB[node << 1 | 1],
            segK[node], segB[node]);
}

void update(int node, int l, int r, int pos, ll k, ll b) {
    if (l == r) {
        segK[node] = k;
        segB[node] = b;
        return;
    }
    int mid = (l + r) >> 1;
    if (pos <= mid) update(node << 1, l, mid, pos, k, b);
    else update(node << 1 | 1, mid + 1, r, pos, k, b);
    combine(segK[node << 1], segB[node << 1],
            segK[node << 1 | 1], segB[node << 1 | 1],
            segK[node], segB[node]);
}

// Returns the composition of [ql,qr] through (k,b).
void query(int node, int l, int r, int ql, int qr, ll &k, ll &b) {
    if (ql <= l && r <= qr) {
        k = segK[node];
        b = segB[node];
        return;
    }
    int mid = (l + r) >> 1;
    if (qr <= mid) {
        query(node << 1, l, mid, ql, qr, k, b);
    } else if (ql > mid) {
        query(node << 1 | 1, mid + 1, r, ql, qr, k, b);
    } else {
        ll kL, bL, kR, bR;
        query(node << 1, l, mid, ql, qr, kL, bL);
        query(node << 1 | 1, mid + 1, r, ql, qr, kR, bR);
        combine(kL, bL, kR, bR, k, b);
    }
}

int main() {
    if (scanf("%d%d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; i++) {
        scanf("%lld%lld", &baseK[i], &baseB[i]);
    }
    build(1, 1, n);
    char op[4];
    for (int t = 0; t < m; t++) {
        scanf("%s", op);
        if (op[0] == 'M') {
            int i;
            ll k, b;
            scanf("%d%lld%lld", &i, &k, &b);
            update(1, 1, n, i, k % MOD, b % MOD);
        } else {
            int l, r;
            ll x, k, b;
            scanf("%d%d%lld", &l, &r, &x);
            query(1, 1, n, l, r, k, b);
            printf("%lld\n", (k * (x % MOD) + b) % MOD);
        }
    }
    return 0;
}

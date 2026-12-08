// LOJ-6099  "Hua Shen travels the world"
// Operations on an array: (1) range sum query, (2) range floor-square-root.
// Constraints: n <= 1e5, m <= 2e5, 0 <= a_i <= 1e9.
//
// Key idea (amortized analysis):
//   For x <= 1e9 the chain x, floor(sqrt(x)), floor(sqrt(floor(sqrt(x)))), ...
//   reaches 1 after at most 5 steps:
//   1e9 -> 31622 -> 177 -> 13 -> 3 -> 1.
//   Once a value is 0 or 1 it never changes again.
//   A segment tree keeps sum[] and mx[] (maximum in the node).
//   If mx[p] <= 1 then every element of that node is already fixed, so an
//   update stops immediately at that node. Therefore each leaf is modified at
//   most 5 times in total, and the total work is
//       O( (n * 5 + m) * log n )   time,   O(n) memory.
//
// No silent clamping is used: query ranges are used exactly as given.
#include <cstdio>
#include <cmath>
#include <algorithm>
using namespace std;
typedef long long ll;

const int MAXN = 100005;
int n, m;
ll a[MAXN];
ll sum[MAXN << 2];
int mx[MAXN << 2];

static inline ll isqrt_ll(ll x) {
    if (x <= 0) return 0;
    ll s = (ll)sqrtl((long double)x);
    while ((s + 1) * (s + 1) <= x) ++s;
    while (s * s > x) --s;
    return s;
}

void build(int p, int l, int r) {
    if (l == r) {
        sum[p] = mx[p] = (int)a[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(p << 1, l, mid);
    build(p << 1 | 1, mid + 1, r);
    sum[p] = sum[p << 1] + sum[p << 1 | 1];
    mx[p] = max(mx[p << 1], mx[p << 1 | 1]);
}

void update(int p, int l, int r, int ql, int qr) {
    if (qr < l || r < ql) return;
    if (mx[p] <= 1) return;              // whole node already fixed
    if (l == r) {
        a[l] = isqrt_ll(a[l]);
        sum[p] = mx[p] = (int)a[l];
        return;
    }
    int mid = (l + r) >> 1;
    update(p << 1, l, mid, ql, qr);
    update(p << 1 | 1, mid + 1, r, ql, qr);
    sum[p] = sum[p << 1] + sum[p << 1 | 1];
    mx[p] = max(mx[p << 1], mx[p << 1 | 1]);
}

ll query(int p, int l, int r, int ql, int qr) {
    if (qr < l || r < ql) return 0;
    if (ql <= l && r <= qr) return sum[p];
    int mid = (l + r) >> 1;
    return query(p << 1, l, mid, ql, qr) + query(p << 1 | 1, mid + 1, r, ql, qr);
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; ++i) scanf("%lld", &a[i]);
    build(1, 1, n);
    scanf("%d", &m);
    for (int i = 0; i < m; ++i) {
        int k, l, r;
        scanf("%d%d%d", &k, &l, &r);
        if (k == 1) printf("%lld\n", query(1, 1, n, l, r));
        else update(1, 1, n, l, r);
    }
    return 0;
}

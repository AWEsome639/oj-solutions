#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MAXN = 100005;
const ll INF = 4e18;

int n, m, p;
ll A[MAXN];

namespace SGT {
#define lc (nd << 1)
#define rc (nd << 1 | 1)
    ll datMax[MAXN << 2], dat[MAXN << 2];

    ll Qry(int nd, int L, int R, ll k) {
        if (L == R) return datMax[nd] > k ? k + L : INF;
        int Mid = (L + R) >> 1;
        if (k < datMax[rc]) return min(dat[nd], Qry(rc, Mid + 1, R, k));
        return Qry(lc, L, Mid, k);
    }

    void maintain(int nd, int L, int R) {
        int Mid = (L + R) >> 1;
        datMax[nd] = max(datMax[lc], datMax[rc]);
        dat[nd] = Qry(lc, L, Mid, datMax[rc]);
    }

    void build(int nd, int L, int R) {
        if (L == R) { datMax[nd] = A[L] - L; return; }
        int Mid = (L + R) >> 1;
        build(lc, L, Mid);
        build(rc, Mid + 1, R);
        maintain(nd, L, R);
    }

    void Mdy(int nd, int L, int R, int pos, ll val) {
        if (L == R) { datMax[nd] = val - L; return; }
        int Mid = (L + R) >> 1;
        if (pos <= Mid) Mdy(lc, L, Mid, pos, val);
        else Mdy(rc, Mid + 1, R, pos, val);
        maintain(nd, L, R);
    }
#undef lc
#undef rc
}

int main() {
    if (scanf("%d%d%d", &n, &m, &p) != 3) return 0;
    for (int i = 1; i <= n; i++) scanf("%lld", &A[i]);
    SGT::build(1, 1, n);

    ll ans = SGT::Qry(1, 1, n, SGT::datMax[1] - n) + n;
    printf("%lld\n", ans);

    for (int i = 1; i <= m; i++) {
        ll x, y;
        scanf("%lld%lld", &x, &y);
        if (p) { x ^= ans; y ^= ans; }
        SGT::Mdy(1, 1, n, (int)x, y);
        ans = SGT::Qry(1, 1, n, SGT::datMax[1] - n) + n;
        printf("%lld\n", ans);
    }
    return 0;
}

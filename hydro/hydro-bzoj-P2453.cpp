// bzoj P2453 Maintain the Queue -- Mo's algorithm with modifications
// n,m <= 10000, at most 1000 modifications, colors in [1,1e6]
// O(n^(5/3)) with block size n^(2/3)
#include <cstdio>
#include <cmath>
#include <algorithm>
using namespace std;

const int MAXN = 10005;
const int MAXC = 1000005;

int n, m;
int a[MAXN];      // current array during processing
int cur[MAXN];    // color right now while reading (to fill old color of mods)
int cnt[MAXC];
int ans[MAXN];
int B;

struct Query { int l, r, t, id; };
struct Mod   { int p, nc, oc; };

Query qs[MAXN];
Mod   ms[MAXN];
int qn, mn;

bool cmpQ(const Query &x, const Query &y) {
    int bx = x.l / B, by = y.l / B;
    if (bx != by) return bx < by;
    int rx = x.r / B, ry = y.r / B;
    if (rx != ry) return rx < ry;
    return x.t < y.t;
}

int curAns;

static inline void addP(int p) { if (cnt[a[p]]++ == 0) ++curAns; }
static inline void delP(int p) { if (--cnt[a[p]] == 0) --curAns; }

int main() {
    if (scanf("%d%d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; ++i) { scanf("%d", &a[i]); cur[i] = a[i]; }
    for (int i = 0; i < m; ++i) {
        char op[4];
        if (scanf("%1s", op) != 1) break;
        if (op[0] == 'Q') {
            int l, r;
            scanf("%d%d", &l, &r);
            if (l > r) { int t2 = l; l = r; r = t2; }
            qs[qn].l = l; qs[qn].r = r; qs[qn].t = mn; qs[qn].id = qn; ++qn;
        } else {
            int x, c;
            scanf("%d%d", &x, &c);
            ms[mn].p = x; ms[mn].nc = c; ms[mn].oc = cur[x]; ++mn; cur[x] = c;
        }
    }

    B = (int)pow((double)n, 2.0 / 3.0);
    if (B < 1) B = 1;

    sort(qs, qs + qn, cmpQ);

    int L = 1, R = 0, T = 0;   // window [L,R], T modifications applied
    for (int i = 0; i < qn; ++i) {
        int l = qs[i].l, r = qs[i].r, t = qs[i].t;
        while (T < t) {
            Mod &md = ms[T];
            if (L <= md.p && md.p <= R) {
                if (--cnt[a[md.p]] == 0) --curAns;
                if (cnt[md.nc]++ == 0) ++curAns;
            }
            a[md.p] = md.nc;
            ++T;
        }
        while (T > t) {
            --T;
            Mod &md = ms[T];
            if (L <= md.p && md.p <= R) {
                if (--cnt[a[md.p]] == 0) --curAns;
                if (cnt[md.oc]++ == 0) ++curAns;
            }
            a[md.p] = md.oc;
        }
        while (L > l) addP(--L);
        while (R < r) addP(++R);
        while (L < l) delP(L++);
        while (R > r) delP(R--);
        ans[qs[i].id] = curAns;
    }

    for (int i = 0; i < qn; ++i) printf("%d\n", ans[i]);
    return 0;
}

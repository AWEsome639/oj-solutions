// Hydro luogu-P1903  [template] Mo's algorithm with modifications / colors
//
// Model: the input is a sequence of "query" and "modify" operations.  Answer
// each query (number of distinct colors on [l,r]) offline.
//
// Key idea (3-D Mo / Mo with modifications):
//   For the i-th query let t_i = number of modifications that happened before
//   it.  Then the query is the triple (l_i, r_i, t_i).  Take a window
//   [L,R] and a "time" T, keep cnt[color] and cur = #colors with cnt>0.
//   Moving L/R is the usual add/remove.  Moving T forward means executing the
//   next modification, backward means undoing it -- possible because every
//   modification stores (position, old color, new color).  A modification only
//   touches the answer when its position lies inside the current window, but
//   a[p] must be updated in every case so that the array always equals the
//   state "after T modifications".
//
// Sorting (all three pointers then move monotonically inside a block):
//   by block(l), then by block(r) (alternating direction, snake order),
//   then by t (also alternating).  This is the standard 3-D Hilbert-free order.
//   Let B be the block size: L moves O(m*B), R moves O(n) per l-block, and the
//   time pointer moves O(n) inside every (l-block, r-block) pair, i.e.
//   O((n/B)^2 * n) total.  Minimising m*B + n^2/B^2 * ... gives B = n^(2/3)
//   and the total complexity O(n^(5/3)) for n = m.  Here n,m <= 133333.
//
// Color values are <= 1e6, so a plain int array cnt[1e6+5] gives O(1) updates.
// Only scanf/printf are used (no hand-written buffered reader).
// Single test case per run: the number of answer lines equals the number of
// 'Q' operations (checked in the test harness).
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 140005;      // n <= 133333
const int MAXC = 1000005;     // colors <= 1e6

int n, m;
int init_a[MAXN];             // colors at time 0
int a[MAXN];                  // colors at the current time T
int cnt[MAXC];                // occurrences of each color inside [L,R]
int ans[MAXN];

struct Query  { int l, r, t, id; };
struct Modify { int p, oldc, newc; };

Query  qs[MAXN];
Modify ms[MAXN];
int qn = 0, mn = 0;
int blk = 1;

bool cmpQ(const Query &x, const Query &y) {
    int bx = x.l / blk, by = y.l / blk;
    if (bx != by) return bx < by;                       // block of l
    int rx = x.r / blk, ry = y.r / blk;
    if (rx != ry) return (bx & 1) ? (rx > ry) : (rx < ry);  // snake on r
    return (bx & 1) ? (x.t > y.t) : (x.t < y.t);        // then on time
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; i++) { scanf("%d", &init_a[i]); a[i] = init_a[i]; }

    static int now[MAXN];       // needed to know the old color of a modification
    for (int i = 1; i <= n; i++) now[i] = init_a[i];

    for (int k = 0; k < m; k++) {
        char op[4];
        scanf("%s", op);
        if (op[0] == 'Q') {                       // Q l r
            int l, r; scanf("%d %d", &l, &r);
            ++qn;
            qs[qn].l = l; qs[qn].r = r; qs[qn].t = mn; qs[qn].id = qn;
        } else {                                  // R p c
            int p, c; scanf("%d %d", &p, &c);
            ++mn;
            ms[mn].p = p; ms[mn].oldc = now[p]; ms[mn].newc = c;
            now[p] = c;
        }
    }

    for (int i = 1; i <= n; i++) a[i] = init_a[i];   // back to time 0

    blk = (int)pow((double)n, 2.0 / 3.0);            // n^(2/3)
    if (blk < 1) blk = 1;

    sort(qs + 1, qs + qn + 1, cmpQ);

    int L = 1, R = 0, T = 0, cur = 0;                // empty window, time 0
    for (int i = 1; i <= qn; i++) {
        int ql = qs[i].l, qr = qs[i].r, qt = qs[i].t;

        while (T < qt) {                             // execute modification T+1
            ++T;
            int p = ms[T].p;
            if (p >= L && p <= R) {
                if (--cnt[a[p]] == 0) --cur;
                a[p] = ms[T].newc;
                if (cnt[a[p]]++ == 0) ++cur;
            } else {
                a[p] = ms[T].newc;                   // outside window: still sync
            }
        }
        while (T > qt) {                             // undo modification T
            int p = ms[T].p;
            if (p >= L && p <= R) {
                if (--cnt[a[p]] == 0) --cur;
                a[p] = ms[T].oldc;
                if (cnt[a[p]]++ == 0) ++cur;
            } else {
                a[p] = ms[T].oldc;
            }
            --T;
        }

        while (L > ql) { int p = --L; if (cnt[a[p]]++ == 0) ++cur; }
        while (R < qr) { int p = ++R; if (cnt[a[p]]++ == 0) ++cur; }
        while (L < ql) { int p = L++; if (--cnt[a[p]] == 0) --cur; }
        while (R > qr) { int p = R--; if (--cnt[a[p]] == 0) --cur; }

        ans[qs[i].id] = cur;
    }

    for (int i = 1; i <= qn; i++) printf("%d\n", ans[i]);
    return 0;
}

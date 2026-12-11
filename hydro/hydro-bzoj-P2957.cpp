// BZOJ P2957 / Hydro bzoj-P2957 : Lou Fang Chong Jian (rebuilding)
// Problem source: China national team Tsinghua training camp 2012-2013, day 1.
//
// Model
// -----
// Building i is the vertical segment from (i,0) to (i,h[i]).  Building i is
// visible iff some point of it, of positive height, sees (0,0) without being
// blocked by buildings 1..i-1.  That is equivalent to
//
//     h[i]/i > max_{j<i} h[j]/j          (strictly greater)
//
// Proof sketch: the ray from (0,0) with slope s hits column j at height s*j.
// Building i is hidden exactly when every point (i,t), t>0, has t/i <= the
// best previous slope, so all its points are behind the upper hull formed by
// earlier buildings.  Conversely a strictly larger slope lifts part of the
// building above that hull.  Equality means the ray grazes the top of an
// earlier building: the open segment is still blocked, hence the strict ">".
//
// So the answer after every update is: how many prefix maxima (strictly
// increasing) does the array s[i] = h[i]/i have.  A point update changes one
// s[i]; we need the number of prefix maxima of the whole array after each of
// m <= 1e5 point updates.
//
// Segment tree node invariant
// ---------------------------
// For a node covering [l,r] we store
//   * best  = max_{i in [l,r]} s[i]                (as an exact fraction)
//   * cnt   = number of strict prefix maxima of s inside [l,r] when the
//             baseline (max slope seen before l) is 0.
//
// Merge.  Let L,R be the children.  Then
//   best = max(best[L], best[R])
//   cnt  = cnt[L] + walk(R, best[L])
// where walk(o, base) = number of strict prefix maxima inside node o when the
// baseline before its segment equals base.
//
// walk(o, base):
//   * if best[o] <= base  -> 0            (nothing inside beats the baseline)
//   * if o is a leaf      -> 1            (best[o] > base)
//   * if best[left] <= base -> walk(right, base)
//        (left child contributes nothing, so the baseline entering right
//         child is still base)
//   * otherwise           -> walk(left, base) + (cnt[o] - cnt[left])
//        (the baseline entering right child is best[left]; by definition
//         cnt[o] = cnt[left] + that right-child count, so the second term is
//         exactly walk(right, best[left]))
//
// An update touches O(log n) nodes; each push-up calls walk once, which is
// O(log n), hence O(log^2 n) per update and O((n+m) log^2 n) overall.
//
// Exact arithmetic: slopes are stored as (numerator y, denominator x) and
// compared by cross multiplication y1*x2 > y2*x1.  With y <= 1e9 and x <= 1e5
// the product is at most 1e14, which fits in 64-bit signed integers.
// (Using floating point here is a classic source of wrong answers on ties.)

#include <cstdio>
#include <algorithm>

using namespace std;

const int MAXN = 100005;

int n, m;
long long num[MAXN << 2];   // numerator of best slope, i.e. height
long long den[MAXN << 2];   // denominator of best slope, i.e. index (always > 0)
int cnt[MAXN << 2];         // number of strict prefix maxima inside the segment

// s1 > s2, where s1 = n1/d1 and s2 = n2/d2, all quantities non-negative.
static inline bool slopeGt(long long n1, long long d1, long long n2, long long d2) {
    return n1 * d2 > n2 * d1;
}

// Number of strict prefix maxima inside node o's segment when every element
// is compared against baseline = bn/bd.
int walk(int o, int l, int r, long long bn, long long bd) {
    if (!slopeGt(num[o], den[o], bn, bd)) return 0;   // whole segment blocked
    if (l == r) return 1;                             // leaf strictly above base
    int mid = (l + r) >> 1;
    int lc = o << 1, rc = o << 1 | 1;
    if (!slopeGt(num[lc], den[lc], bn, bd)) {
        // Left half contributes nothing, baseline for right half is unchanged.
        return walk(rc, mid + 1, r, bn, bd);
    }
    // Left half contributes walk(left, base); the right half contribution was
    // already stored relative to baseline best[left].
    return walk(lc, l, mid, bn, bd) + (cnt[o] - cnt[lc]);
}

void pushUp(int o, int l, int r) {
    int mid = (l + r) >> 1;
    int lc = o << 1, rc = o << 1 | 1;
    // best slope of the union
    if (slopeGt(num[lc], den[lc], num[rc], den[rc])) {
        num[o] = num[lc];
        den[o] = den[lc];
    } else {
        num[o] = num[rc];
        den[o] = den[rc];
    }
    // visible count: left part plus what the right part adds above best[left]
    cnt[o] = cnt[lc] + walk(rc, mid + 1, r, num[lc], den[lc]);
}

void update(int o, int l, int r, int pos, long long h) {
    if (l == r) {
        num[o] = h;
        den[o] = pos;                 // slope = h / pos
        cnt[o] = slopeGt(h, pos, 0, 1) ? 1 : 0;
        return;
    }
    int mid = (l + r) >> 1;
    if (pos <= mid) update(o << 1, l, mid, pos, h);
    else            update(o << 1 | 1, mid + 1, r, pos, h);
    pushUp(o, l, r);
}

void build(int o, int l, int r) {
    if (l == r) {
        num[o] = 0;                   // initial height 0
        den[o] = l;                   // slope 0 / l = 0
        cnt[o] = 0;                   // 0 is not strictly above baseline 0
        return;
    }
    int mid = (l + r) >> 1;
    build(o << 1, l, mid);
    build(o << 1 | 1, mid + 1, r);
    pushUp(o, l, r);
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    build(1, 1, n);
    for (int i = 0; i < m; ++i) {
        int x;
        long long y;
        scanf("%d %lld", &x, &y);
        update(1, 1, n, x, y);
        printf("%d\n", cnt[1]);
    }
    return 0;
}

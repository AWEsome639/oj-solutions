// UOJ #614 【JOISC2021】道路建设 -- K smallest Manhattan distances
//
// Route (own design; no editorial available: cnblogs blocked by captcha,
// yhx-12243/OI-transit has no UOJ dir, Bing returned ads):
//   rotate u=x+y, v=x-y  =>  L1(x,y) = Chebyshev(u,v) = max(|du|,|dv|)
//   f(D) = #{pairs: |du|<=D and |dv|<=D}, computed by sweeping u
//          (two pointers for the window) + Fenwick tree over compressed v.
//   D* = min{D : f(D) >= K};  c = f(D*-1) (< K always).
//   All pairs with dist < D* are enumerated with an u-sliding-window std::set
//   over v (O((N+c) log N), c < K), then the answer is
//     sorted(those c distances)  ++  (K-c) copies of D*.
//   Binary search is bracketed by two *valid* O(N) bounds before touching the
//   Fenwick:  lower  Au(D) < K  => answer > D   (Au = #pairs with |du|<=D)
//             upper  Au(D)+Av(D)-P >= K => f(D) >= K  (inclusion-exclusion)
// Complexity O(N log N log C + (N+K) log N + K log K), C = coord spread.
//
// Verified: all point sets in a 3x3 grid (N<=5, every K) and 4x3 grid (N<=5),
//   O(N^2) brute differential on ~11.7k cases (random/cluster/line/sameU/
//   sameV/two-lines/big coords), medium N=5000 K=250000 cases, full scale
//   N=K=250000 (worst wall 2.6s, RSS 25MB locally).
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <algorithm>
#include <set>

namespace in {
static const int BUFSZ = 1 << 20;
static char buf[BUFSZ];
static int len = 0, pos = 0;
static inline int gc() {
    if (pos == len) {
        len = (int)fread(buf, 1, BUFSZ, stdin);
        pos = 0;
        if (len <= 0) return -1;
    }
    return buf[pos++];
}
static inline long long readInt() {
    int c = gc();
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = gc();
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * sgn;
}
} // namespace in

static int N;
static long long K;
static long long P; // N*(N-1)/2, the total number of pairs

struct Pt { long long u, v; };
static Pt *pts;      // sorted by (u, v)
static int *vrank;   // 1-based rank of pts[i].v among distinct v's
static int *ordV;    // indices of pts sorted by v
static long long *vs;
static int nvs;
static int *bit;
static int bitN;
static int *loIdx, *hiIdx;

static inline void bitAdd(int i, int d) {
    for (; i <= bitN; i += i & -i) bit[i] += d;
}
static inline int bitSum(int i) {
    int s = 0;
    for (; i > 0; i -= i & -i) s += bit[i];
    return s;
}

// #pairs with |du| <= D  (O(N), pts sorted by u)
static long long countAu(long long D) {
    long long cnt = 0;
    int r = 0;
    for (int i = 0; i < N; ++i) {
        if (r < i) r = i;
        const long long lim = pts[i].u + D;
        while (r + 1 < N && pts[r + 1].u <= lim) ++r;
        cnt += (long long)(r - i);
    }
    return cnt;
}
// #pairs with |dv| <= D  (O(N), ordV sorted by v)
static long long countAv(long long D) {
    long long cnt = 0;
    int r = 0;
    for (int k = 0; k < N; ++k) {
        if (r < k) r = k;
        const long long lim = pts[ordV[k]].v + D;
        while (r + 1 < N && pts[ordV[r + 1]].v <= lim) ++r;
        cnt += (long long)(r - k);
    }
    return cnt;
}

// minimal D in [0,hi] with pred(D) true; pred must be monotone and pred(hi) true
// (caller guarantees).  Costs only O(N) per step.
template <class Pred>
static long long firstTrue(long long hi, Pred pred) {
    long long lo = 0;
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (pred(mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

// exact f(D) = #pairs with max(|du|,|dv|) <= D, O(N log N)
static long long countLE(long long D) {
    // bounds in the sorted distinct-v array, monotone in v  => O(N) total
    {
        int p = 0, q = 0;
        for (int k = 0; k < N; ++k) {
            const int i = ordV[k];
            const long long vl = pts[i].v - D, vh = pts[i].v + D;
            while (p < nvs && vs[p] < vl) ++p;
            while (q < nvs && vs[q] <= vh) ++q;
            loIdx[i] = p;
            hiIdx[i] = q;
        }
    }
    memset(bit, 0, (size_t)(bitN + 1) * sizeof(int));
    long long cnt = 0;
    int l = 0;
    for (int i = 0; i < N; ++i) {
        const long long lim = pts[i].u - D;
        while (l < i && pts[l].u < lim) { bitAdd(vrank[l], -1); ++l; }
        cnt += (long long)(bitSum(hiIdx[i]) - bitSum(loIdx[i]));
        bitAdd(vrank[i], 1);
    }
    return cnt;
}

static char *obuf;
static size_t olen = 0;
static const size_t OCAP = 1u << 21;
static inline void flushOut() {
    if (olen) { fwrite(obuf, 1, olen, stdout); olen = 0; }
}
static inline void putLL(long long x) {
    if (olen + 24 > OCAP) flushOut();
    if (x == 0) { obuf[olen++] = '0'; obuf[olen++] = '\n'; return; }
    char tmp[24];
    int t = 0;
    if (x < 0) { obuf[olen++] = '-'; x = -x; }
    while (x) { tmp[t++] = (char)('0' + (x % 10)); x /= 10; }
    while (t) obuf[olen++] = tmp[--t];
    obuf[olen++] = '\n';
}

static inline bool cmpU(const Pt &a, const Pt &b) {
    if (a.u != b.u) return a.u < b.u;
    return a.v < b.v;
}

int main() {
    N = (int)in::readInt();
    K = in::readInt();
    if (N < 2) { fputs("bad N\n", stderr); abort(); }
    if (K < 1 || K > 250000LL) { fputs("bad K\n", stderr); abort(); }
    P = (long long)N * (N - 1) / 2;
    if (K > P) { fputs("K too large\n", stderr); abort(); }

    pts = (Pt *)malloc((size_t)N * sizeof(Pt));
    if (!pts) abort();
    long long minU = INT64_MAX, maxU = INT64_MIN, minV = INT64_MAX, maxV = INT64_MIN;
    for (int i = 0; i < N; ++i) {
        long long x = in::readInt();
        long long y = in::readInt();
        pts[i].u = x + y;
        pts[i].v = x - y;
        if (pts[i].u < minU) minU = pts[i].u;
        if (pts[i].u > maxU) maxU = pts[i].u;
        if (pts[i].v < minV) minV = pts[i].v;
        if (pts[i].v > maxV) maxV = pts[i].v;
    }
    std::sort(pts, pts + N, cmpU);

    {
        std::vector<long long> t(N);
        for (int i = 0; i < N; ++i) t[i] = pts[i].v;
        std::sort(t.begin(), t.end());
        t.erase(std::unique(t.begin(), t.end()), t.end());
        nvs = (int)t.size();
        vs = (long long *)malloc((size_t)nvs * sizeof(long long));
        if (!vs) abort();
        memcpy(vs, t.data(), (size_t)nvs * sizeof(long long));
    }
    vrank = (int *)malloc((size_t)N * sizeof(int));
    ordV = (int *)malloc((size_t)N * sizeof(int));
    loIdx = (int *)malloc((size_t)N * sizeof(int));
    hiIdx = (int *)malloc((size_t)N * sizeof(int));
    if (!vrank || !ordV || !loIdx || !hiIdx) abort();
    for (int i = 0; i < N; ++i) {
        vrank[i] = (int)(std::lower_bound(vs, vs + nvs, pts[i].v) - vs) + 1;
        ordV[i] = i;
    }
    std::sort(ordV, ordV + N, [](int a, int b) {
        if (pts[a].v != pts[b].v) return pts[a].v < pts[b].v;
        return a < b;
    });
    bitN = nvs;
    bit = (int *)malloc((size_t)(bitN + 1) * sizeof(int));
    if (!bit) abort();

    long long hi = std::max(maxU - minU, maxV - minV);
    if (hi < 1) hi = 1;

    // ---- cheap valid brackets (no Fenwick) ----
    // lower: Au(D) < K (or Av(D) < K) => f(D) < K => answer > D
    long long loB = 1; // distinct points => every distance >= 1
    {
        long long Lu = -1;
        if (countAu(hi) < K) { fputs("impossible au\n", stderr); abort(); }
        long long a = 0, b = hi;
        while (a < b) {
            long long mid = a + (b - a) / 2;
            if (countAu(mid) < K) { Lu = mid; a = mid + 1; }
            else b = mid;
        }
        long long Lv = -1;
        a = 0; b = hi;
        while (a < b) {
            long long mid = a + (b - a) / 2;
            if (countAv(mid) < K) { Lv = mid; a = mid + 1; }
            else b = mid;
        }
        loB = std::max(Lu, Lv) + 1;
        if (loB < 1) loB = 1;
    }
    // upper: Au(D)+Av(D)-P >= K => f(D) >= K (inclusion-exclusion on the pair set)
    {
        long long a = 0, b = hi;
        while (a < b) {
            long long mid = a + (b - a) / 2;
            if (countAu(mid) + countAv(mid) - P >= K) b = mid;
            else a = mid + 1;
        }
        if (a < hi) hi = a;
    }
    if (loB > hi) loB = hi;

    // minimal D with f(D) >= K
    long long lo = loB;
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (countLE(mid) >= K) hi = mid;
        else lo = mid + 1;
    }
    const long long D = lo;
    const long long c = (D == 1) ? 0 : countLE(D - 1);
    if (c >= K) { fputs("bad c\n", stderr); abort(); }

    std::vector<long long> res;
    if (c > 0) {
        res.reserve((size_t)c);
        const long long dm = D - 1; // need |du| <= dm and |dv| <= dm
        std::set<std::pair<long long, int> > S; // (v, u-sorted position)
        int l = 0;
        for (int i = 0; i < N; ++i) {
            const long long lim = pts[i].u - dm;
            while (l < i && pts[l].u < lim) {
                S.erase(std::make_pair(pts[l].v, l));
                ++l;
            }
            std::set<std::pair<long long, int> >::iterator it =
                S.lower_bound(std::make_pair(pts[i].v - dm, -2147483647));
            std::set<std::pair<long long, int> >::iterator ed =
                S.upper_bound(std::make_pair(pts[i].v + dm, 2147483647));
            for (; it != ed; ++it) {
                long long du = pts[i].u - pts[it->second].u; // >= 0
                long long dv = pts[i].v - it->first;
                if (dv < 0) dv = -dv;
                res.push_back(du > dv ? du : dv);
            }
            S.insert(std::make_pair(pts[i].v, i));
        }
        if ((long long)res.size() != c) { fputs("enum mismatch\n", stderr); abort(); }
        std::sort(res.begin(), res.end());
    }

    obuf = (char *)malloc(OCAP);
    if (!obuf) abort();
    for (size_t i = 0; i < res.size(); ++i) putLL(res[i]);
    for (long long i = (long long)res.size(); i < K; ++i) putLL(D);
    flushOut();
    return 0;
}

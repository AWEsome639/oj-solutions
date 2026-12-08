// LibreOJ 4148 (API id 43359) -- "Fish 3", JOISC 2024 Day1 T1.
//
// MODEL.
// Let A_i = number of A-foods eaten by fish i, B_i = number of B-foods
// eaten by fish i.  Fish i gets D*A_i + sum_{k<=i} B_k intelligence.
// Put b_i = sum_{k<=i} B_k.  Then b is non-decreasing and b_i >= 0, and for
// a query [L,R] we need D*A_i + b_i = C_i for every i in [L,R]
// (fish outside [L,R] are free, so they impose no restriction).
//
// With a_i = A_i = (C_i - b_i)/D we get b_i = C_i - D*a_i, hence
//   b_i <= b_{i+1}  <=>  a_i >= a_{i+1} + ceil((C_i - C_{i+1})/D),
//   b_i >= 0        <=>  a_i <= floor(C_i/D),
//   a_i >= 0        (and b_i == C_i mod D holds automatically).
// So we minimise sum a_i over  a_i >= max(0, a_{i+1} + w_i), where
//   w_i = ceil((C_i - C_{i+1}) / D)   (i = 1..N-1)
// and check a_i <= F_i = floor(C_i/D).  Minimising from the right is optimal
// because every constraint is a lower bound on a_i, and a smaller a_i never
// hurts any other constraint, so
//   a_R = 0,  a_i = max(0, a_{i+1} + w_i).
//
// PREFIX SUMS.  Let P_0 = 0, P_i = sum_{k<=i} w_k.  Then
//   a_i = max(0, max_{k in [i,R-1]} (P_k - P_{i-1}))
//       = U_i - P_{i-1},  U_i = max_{k in [i-1,R-1]} P_k,
// since P_{i-1} itself is inside the max, the clamp is automatic.
// Hence answer(L,R) = sum_{i=L..R} U_i - sum_{j=L-1..R-1} P_j; the second
// sum is a static prefix-of-prefix sum.
//
// PROCESSING BY R.  For a fixed R the sequence U_1..U_R is non-increasing.
// Going from R to R+1, the new index P_R enters every range, so
//   U_i <- max(U_i, P_R) for i <= R, and U_{R+1} = P_R.
// Keeping U as a stack of blocks (value, count) with non-increasing values:
// pop the blocks whose value is <= P_R, merge them with the new position into
// one block of value P_R.  Cumulative counts and cumulative value sums are
// stored with the blocks, so sum_{i=L..R} U_i is "total minus a prefix",
// the prefix being found by a binary search over the cumulative counts.
//
// FEASIBILITY.  a_i <= F_i for all i in [L,R] is equivalent to
//   max_{k in [i-1,R-1]} P_k <= P_{i-1} + F_i   for all i in [L,R].
// Precompute bad[i] = smallest k >= i with P_k > P_{i-1} + F_i (INF if none)
// with a max segment tree, then the query is feasible iff
//   min_{i in [L,R]} bad[i] >= R
// (bad[i] >= i always, so i = R never violates; a static sparse table gives
// the range minimum).
//
// COMPLEXITY: O((N+Q) log N) time, O(N log N) memory.

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;

static const int INFB = 1 << 29;

// ceil(x / d) for d > 0, correct for negative x as well.
static ll cdiv(ll x, ll d) {
    if (x >= 0) return (x + d - 1) / d;
    return -((-x) / d);
}

// ---------- fast input ----------
static char *ibuf;
static int ipos = 0, ilen = 0;
static int readChar() {
    if (ipos >= ilen) {
        ilen = (int)fread(ibuf, 1, 1 << 20, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}
static ll readLL() {
    int c = readChar();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = readChar();
    ll s = 1;
    if (c == '-') { s = -1; c = readChar(); }
    ll x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = readChar(); }
    return x * s;
}
static int readInt() { return (int)readLL(); }

// ---------- max segment tree: first index >= l with value > x ----------
struct MaxSeg {
    int n;
    vector<ll> t;
    void build(const vector<ll> &a) {
        n = 1;
        while (n < (int)a.size()) n <<= 1;
        t.assign(2 * n, LLONG_MIN);
        for (size_t i = 0; i < a.size(); i++) t[n + (int)i] = a[i];
        for (int i = n - 1; i >= 1; i--) t[i] = max(t[2 * i], t[2 * i + 1]);
    }
    int rec(int node, int lo, int hi, int l, ll x) const {
        if (hi < l || t[node] <= x) return -1;
        if (lo == hi) return lo;
        int mid = (lo + hi) >> 1;
        int r = rec(node << 1, lo, mid, l, x);
        if (r != -1) return r;
        return rec(node << 1 | 1, mid + 1, hi, l, x);
    }
    int firstGreater(int l, ll x) const {
        if (l >= n) return -1;
        return rec(1, 0, n - 1, l, x);
    }
};

int main() {
    ibuf = (char *)malloc(1 << 20);
    int N = readInt();
    ll D = readLL();
    vector<ll> C(N + 1);
    for (int i = 1; i <= N; i++) C[i] = readLL();

    // P[i] = w_1 + ... + w_i, w_i = ceil((C_i - C_{i+1})/D), i = 1..N-1.
    vector<ll> P(N);
    P[0] = 0;
    for (int i = 1; i < N; i++) P[i] = P[i - 1] + cdiv(C[i] - C[i + 1], D);

    // bad[i] = first k >= i with P[k] > P[i-1] + floor(C[i]/D), else INF.
    MaxSeg seg;
    seg.build(P);
    vector<int> bad(N + 1), lg(N + 2);
    for (int i = 1; i <= N; i++) {
        ll thr = P[i - 1] + C[i] / D;
        int k = seg.firstGreater(i, thr);
        bad[i] = (k == -1 ? INFB : k);
    }
    // Sparse table for range minimum of bad[].
    lg[1] = 0;
    for (int i = 2; i <= N + 1; i++) lg[i] = lg[i >> 1] + 1;
    int K = lg[N] + 1;
    vector<vector<int>> st(K, vector<int>(N + 1));
    for (int i = 1; i <= N; i++) st[0][i] = bad[i];
    for (int j = 1; j < K; j++)
        for (int i = 1; i + (1 << j) - 1 <= N; i++)
            st[j][i] = min(st[j - 1][i], st[j - 1][i + (1 << (j - 1))]);
    auto rangeMinBad = [&](int l, int r) {
        int j = lg[r - l + 1];
        return min(st[j][l], st[j][r - (1 << j) + 1]);
    };

    // Static prefix-of-prefix sums of P (needs 128-bit: up to ~9e22).
    vector<i128> PQ(N);
    PQ[0] = P[0];
    for (int i = 1; i < N; i++) PQ[i] = PQ[i - 1] + P[i];

    int Q = readInt();
    vector<int> ql(Q), qr(Q), ord(Q);
    for (int i = 0; i < Q; i++) {
        ql[i] = readInt();
        qr[i] = readInt();
        ord[i] = i;
    }
    sort(ord.begin(), ord.end(), [&](int x, int y) { return qr[x] < qr[y]; });
    vector<ll> ans(Q);

    // Blocks of the non-increasing step function U_1..U_R.
    vector<ll> bval;    // block values
    vector<int> bcnt;   // block lengths
    vector<ll> cs;      // cumulative lengths
    vector<i128> bs;    // cumulative sums of value * length
    cs.reserve(N + 1);
    bs.reserve(N + 1);

    auto prefixU = [&](ll t) -> i128 { // sum of U_1..U_t, t >= 0
        if (t <= 0) return 0;
        int idx = (int)(lower_bound(cs.begin(), cs.end(), t) - cs.begin());
        ll before = (idx == 0 ? 0 : cs[idx - 1]);
        i128 s = (idx == 0 ? 0 : bs[idx - 1]);
        s += (i128)bval[idx] * (t - before);
        return s;
    };

    int ptr = 0;
    for (int R = 1; R <= N; R++) {
        if (R == 1) {
            bval.push_back(P[0]);
            bcnt.push_back(1);
            cs.push_back(1);
            bs.push_back((i128)P[0]);
        } else {
            ll x = P[R - 1];
            long long cnt = 0;
            while (!bval.empty() && bval.back() <= x) {
                cnt += bcnt.back();
                bval.pop_back();
                bcnt.pop_back();
                cs.pop_back();
                bs.pop_back();
            }
            long long len = cnt + 1;
            ll ncs = (cs.empty() ? 0 : cs.back()) + len;
            i128 nbs = (bs.empty() ? 0 : bs.back()) + (i128)x * len;
            bval.push_back(x);
            bcnt.push_back((int)len);
            cs.push_back(ncs);
            bs.push_back(nbs);
        }
        while (ptr < Q && qr[ord[ptr]] == R) {
            int id = ord[ptr++];
            int L = ql[id];
            if (rangeMinBad(L, R) < R) {
                ans[id] = -1;
                continue;
            }
            i128 sumU = bs.back() - prefixU(L - 1);
            i128 stat = PQ[R - 1] - (L >= 2 ? PQ[L - 2] : 0);
            ans[id] = (ll)(sumU - stat); // feasible => <= 3e5 * 1e12, fits
        }
    }

    string out;
    out.reserve((size_t)Q * 8);
    char tmp[32];
    for (int i = 0; i < Q; i++) {
        int len = snprintf(tmp, sizeof(tmp), "%lld\n", ans[i]);
        out.append(tmp, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}

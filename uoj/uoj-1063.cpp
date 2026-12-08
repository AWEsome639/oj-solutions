// UOJ #1063 【统一省选2026】排列游戏  (interactive)
// Submission form: interactive -- must link against the official grader; this file
// is perm.cpp and only needs to implement init() / perm().
//
// Key idea
// --------
// Let P[x] be the value at position x.  For a query [l, r]:
//     query(l, r) = mex{ P[l..r] } = min( minval(P[0..l-1]), minval(P[r+1..n-1]) )
// because the smallest non-negative integer missing from [l, r] is either the
// smallest value strictly left of l, or the smallest value strictly right of r.
// Write  L(l) = min P[0..l-1]   (increasing l, non-increasing, +inf when l = 0)
//        R(r) = min P[r+1..n-1]  (increasing r, non-decreasing, +inf when r = n-1)
// so the whole oracle is determined by the two step functions L and R.
//
// Conversely, the oracle determines them:  query(l, n-1) = L(l),  query(0, r) = R(r).
// With pos0 = position of value 0 one gets every L(l) for l = 1..pos0 and every
// R(r) for r = pos0..n-1 in exactly pos0 + (n-1-pos0) = n queries, and pos0 itself
// is discovered for free as the first l with query(l, n-1) == 0.
//
// From L and R we reconstruct the equivalence class:
//   minv[k] = min position of values 0..k-1 = max{ l in [0,pos0] : L(l) >= k }
//   maxv[k] = max position of values 0..k-1 = min{ r in [pos0,n-1] : R(r) >= k }
// (minv[0] = +inf, maxv[0] = -inf).  Two permutations are considered the same
// guess iff these chains coincide, hence we may return any q with the same chain.
// Value k (k >= 1) sits at position minv[k+1] if the chain grows left, at
// maxv[k+1] if it grows right, and otherwise anywhere strictly inside
// (minv[k], maxv[k]) that is not a chain position.
//
// Query count: exactly n (n-1 if pos0 == n-1); hard cap is 6e5.

#include "perm.h"

#include <vector>

void init(int c, int t) {
    (void)c;
    (void)t;
}

std::vector<int> perm(int n) {
    const int INF = n;  // larger than every value and every position

    // ---- 1. find pos0 and the whole left step function L ----
    // L[0] = +inf, L[l] = min P[0..l-1] for 1 <= l <= pos0.
    std::vector<int> L(n + 2, INF);
    int pos0 = -1;
    for (int l = 1; l <= n - 1; ++l) {
        int a = query(l, n - 1);      // = L(l)
        if (a == 0) {                 // 0 lies strictly left of l
            pos0 = l - 1;
            break;
        }
        L[l] = a;
    }
    if (pos0 < 0) pos0 = n - 1;       // 0 is the very last element

    // ---- 2. right step function R ----
    // R[r] = min P[r+1..n-1] for pos0 <= r <= n-2, R[n-1] = +inf.
    std::vector<int> R(n + 2, INF);
    for (int r = pos0; r <= n - 2; ++r) R[r] = query(0, r);

    // ---- 3. the chain of nested intervals ----
    std::vector<int> minv(n + 1), maxv(n + 1);
    minv[0] = INF;   // +inf: value set empty
    maxv[0] = -1;    // -inf
    int jl = pos0;
    for (int k = 1; k <= n; ++k) {
        while (jl > 0 && L[jl] < k) --jl;   // largest l with L(l) >= k
        minv[k] = jl;
    }
    int jr = pos0;
    for (int k = 1; k <= n; ++k) {
        while (jr < n - 1 && R[jr] < k) ++jr;   // smallest r with R(r) >= k
        maxv[k] = jr;
    }

    // ---- 4. positions that appear in the chain ("boundary" positions) ----
    std::vector<char> isb(n, 0);
    for (int k = 1; k <= n; ++k) {
        isb[minv[k]] = 1;
        isb[maxv[k]] = 1;
    }

    // ---- 5. build q ----
    std::vector<int> q(n, -1), pool;
    q[pos0] = 0;
    int mi = pos0, ma = pos0;
    for (int k = 1; k <= n - 1; ++k) {
        if (minv[k + 1] < mi) {                 // value k extends the left end
            int nm = minv[k + 1];
            for (int x = nm + 1; x < mi; ++x)
                if (!isb[x]) pool.push_back(x);
            mi = nm;
            q[mi] = k;
        } else if (maxv[k + 1] > ma) {          // value k extends the right end
            int nx = maxv[k + 1];
            for (int x = ma + 1; x < nx; ++x)
                if (!isb[x]) pool.push_back(x);
            ma = nx;
            q[ma] = k;
        } else {                                // value k is strictly inside
            if (!pool.empty()) {
                q[pool.back()] = k;
                pool.pop_back();
            } else {                            // defensive only; unreachable in theory
                int x = mi + 1;
                while (x < ma && q[x] >= 0) ++x;
                q[x] = k;
            }
        }
    }
    return q;
}

// LibreOJ 2363 -- "NOIP2016" Angry Birds
// displayId 2363, API id 2363 (getProblem returns meta.id = meta.displayId =
// 2363, so there is no 367-style id mismatch).
// AC 597 / 1378 = 43.32% (live queryProblemSet, 2026-12-05).
//
// Statement (exact meaning, condensed).
//   There are T levels.  In one level n pigs (n <= 18) sit at (x_i, y_i) in
//   the first quadrant, all coordinates distinct, printed with exactly two
//   decimals.  A shot is a curve y = a*x^2 + b*x with a < 0: it leaves the
//   origin, opens downwards, and kills exactly the pigs that lie on it.  For
//   each level print the minimum number of shots needed to kill every pig.
//   The second integer m of a level is only a hint about the data (m = 1:
//   an optimal answer is at most ceil(n/3)+1; m = 2: some optimal shot kills
//   at least floor(n/3) pigs).  It does not change the task and is ignored.
//
// Exact geometry (no floating point is used anywhere).
//   Multiply both coordinates by 100: X_i = 100*x_i and Y_i = 100*y_i are
//   integers in [1,999].  The legal family y = a*x^2 + b*x becomes
//   Y = A*X^2 + B*X with A = a/100 and B = b, so sign(A) = sign(a) and the
//   "opens downwards" condition is exactly A < 0.  Two points with different
//   X determine the curve uniquely:
//       D = X1*X2*(X1 - X2),
//       A = Y1*X2 - Y2*X1,
//       B = X1^2*Y2 - X2^2*Y1,
//   and the curve is legal iff A and D have opposite signs (D != 0, A != 0).
//   A third point (Xk,Yk) lies on that curve iff the integer identity
//       Yk*D == A*Xk^2 + B*Xk
//   holds.  With |X|,|Y| <= 999 every product is below 1e13, so 64-bit is
//   already enough; __int128 is used anyway to make the argument
//   unconditional.  Two pigs with equal X but different Y can never share a
//   shot because Y(X) is single-valued; such pairs are skipped.
//
// DP (bitmask).
//   For every pig i build the list L[i] of masks of all legal curves through
//   i, one mask per pair (i,j), j != i, plus the singleton mask {i}.  Let
//   dp[mask] = minimum number of shots whose kill-sets union to mask.  For
//   the lowest pig i outside mask, any optimal completion has a shot that
//   kills i.  If that shot also kills another not-yet-covered pig j, then it
//   is exactly the unique curve through i and j, which is in L[i]; if it
//   kills only i it is the singleton transition.  Trying every mask in L[i]
//   is therefore complete, and every transition adds the bit of i, so the
//   mask graph is a DAG and processing masks in increasing order is valid.
//
// Correctness proof.
//   (1) Every legal shot is represented.  If it hits two pigs i,j with
//       X_i != X_j, the curve is the unique pair curve and the code stores
//       its exact kill-set mask in L[i]; if it hits only one pig it is the
//       singleton transition, and a curve through one pig always exists:
//       take any A < 0 and B = Y/X - A*X.  A shot hitting two pigs with
//       equal X cannot exist (single-valued Y).
//   (2) The DP is shortest path on the inclusion DAG.  Any DP path of k
//       shots is a legal schedule (each stored mask is a true kill-set), so
//       dp[full] >= OPT.  Conversely, order the shots of an optimal schedule
//       and process them one by one; at each step the shot covering the
//       lowest uncovered pig is one of the transitions enumerated above, so
//       the schedule is a DP path of length OPT and dp[full] <= OPT.
//       Hence dp[full] == OPT.
//   (3) The membership test is an exact integer identity, not an epsilon
//       test: near-degenerate curves cannot be misclassified, and nothing is
//       clamped, truncated, or rounded anywhere in the algorithm.
//
// Complexity.
//   Pair masks: O(n^3).  DP: O(2^n * n) time, O(2^n + n^2) memory per level.
//   With n <= 18 that is about 5e6 transitions per level (T <= 30 only for
//   the smaller n), well inside the 2000 ms / 512 MiB limits.
//
// This file is plain C++14, pure ASCII, and calls no math library function.

#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace {

const int MAXN = 18;
int xs[MAXN], ys[MAXN];          // coordinates * 100, integers in [1,999]
int dp[1 << MAXN];               // dp[mask] = min shots covering exactly mask
std::vector<int> throughMask[MAXN];

// Parse a decimal string with at most two fractional digits into value*100.
// The statement guarantees exactly two decimals, but the parser also accepts
// "7", "7.5" and "7.50" so the preprocessing can never depend on formatting.
int parse100(const std::string& s) {
    int i = 0;
    int sign = 1;
    if (i < (int)s.size() && (s[i] == '-' || s[i] == '+')) {
        if (s[i] == '-') sign = -1;
        ++i;
    }
    int ip = 0;
    while (i < (int)s.size() && s[i] != '.') {
        ip = ip * 10 + (s[i] - '0');
        ++i;
    }
    int frac = 0;
    if (i < (int)s.size() && s[i] == '.') {
        ++i;
        int digits = 0;
        while (i < (int)s.size() && digits < 2) {
            frac = frac * 10 + (s[i] - '0');
            ++i;
            ++digits;
        }
        while (digits < 2) {
            frac *= 10;
            ++digits;
        }
    }
    return sign * (ip * 100 + frac);
}

// Exact test: does pig k lie on Y = A*X^2 + B*X, where the rational
// coefficients are A/D and B/D and D != 0?  All arithmetic is exact.
bool onCurve(int k, long long A, long long B, long long D) {
    __int128 lhs = (__int128)ys[k] * (__int128)D;
    __int128 rhs = (__int128)A * (__int128)xs[k] * (__int128)xs[k]
                 + (__int128)B * (__int128)xs[k];
    return lhs == rhs;
}

}  // namespace

int main() {
    int T;
    if (std::scanf("%d", &T) != 1) return 0;
    while (T-- > 0) {
        int n, m;
        if (std::scanf("%d %d", &n, &m) != 2) return 0;
        (void)m;  // m is a data hint only; the algorithm solves every case
        for (int i = 0; i < n; ++i) {
            char bx[64], by[64];
            if (std::scanf("%63s %63s", bx, by) != 2) return 0;
            xs[i] = parse100(std::string(bx));
            ys[i] = parse100(std::string(by));
        }

        // L[i] starts with the shot that kills only pig i.
        for (int i = 0; i < n; ++i) {
            throughMask[i].clear();
            throughMask[i].push_back(1 << i);
        }

        // Every legal curve through two pigs; its exact kill-set mask is
        // added to the lists of both pigs.
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                if (xs[i] == xs[j]) continue;  // single-valued Y
                const long long Xi = xs[i], Xj = xs[j];
                const long long Yi = ys[i], Yj = ys[j];
                const long long D = Xi * Xj * (Xi - Xj);
                const long long A = Yi * Xj - Yj * Xi;
                const long long B = Xi * Xi * Yj - Xj * Xj * Yi;
                if (A == 0) continue;                    // would mean a == 0
                if ((A > 0) == (D > 0)) continue;        // would mean a > 0
                int mask = 0;
                for (int k = 0; k < n; ++k) {
                    if (onCurve(k, A, B, D)) mask |= (1 << k);
                }
                throughMask[i].push_back(mask);
                throughMask[j].push_back(mask);
            }
        }

        const int full = 1 << n;
        for (int s = 0; s < full; ++s) dp[s] = n + 1;
        dp[0] = 0;
        for (int s = 0; s < full; ++s) {
            const int cur = dp[s];
            if (cur > n) continue;
            const int rem = (full - 1) ^ s;
            if (rem == 0) continue;
            const int i = __builtin_ctz((unsigned)rem);  // lowest uncovered pig
            const int only = s | (1 << i);
            if (dp[only] > cur + 1) dp[only] = cur + 1;
            const std::vector<int>& list = throughMask[i];
            for (std::size_t t = 0; t < list.size(); ++t) {
                const int ns = s | list[t];
                if (dp[ns] > cur + 1) dp[ns] = cur + 1;
            }
        }
        std::printf("%d\n", dp[full - 1]);
    }
    return 0;
}

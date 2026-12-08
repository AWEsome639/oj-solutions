// UOJ #1059 【CTS2026】信号连接  (interactive)
// build: g++ grader.cpp signal.cpp -o signal -std=gnu++14 -O2 -pipe -static -s
//
// Edge weight  w(i,j) = min(a_i*b_j, a_j*b_i).  For a joined set S and a node j:
//   min_{i in S} w(i,j) = min( b_j * phi_j(a) , a_j * phi_j(b) ),
// where phi_j(x) = min_{i in S} x_i if x_j > 0, else max_{i in S} x_i
// (because multiplying by a negative flips min/max; x_j == 0 makes the term 0).
// Min over a whole min() splits: min_j min(f_j,g_j) = min(min_j f_j, min_j g_j),
// and each min_j f_j only needs one extreme inside the two sign classes of b.
// So Prim runs off six ordered sets over [l,r] (a>0, a<0, a==0 and the b twins)
// plus the four extrema of S: O((r-l+1) log(r-l+1)) per query, any signs.
// long long suffices: |answer| <= n * 1e12 <= 1e17.
#include "signal.h"

#include <algorithm>
#include <climits>
#include <set>
#include <unordered_map>
#include <utility>
#include <vector>

namespace {
typedef std::pair<long long, int> P;
typedef std::set<P> S;

std::vector<long long> A, B;  // 1-based, coefficients of the last signal() call
std::unordered_map<long long, long long> memo;  // identical (l,r) asked again

const long long INF = 0x3f3f3f3f3f3f3f3fLL;

inline void take(long long best, int who, long long& res, int& w) {
    if (best < res) { res = best; w = who; }
}
}  // namespace

void signal(int n, std::vector<int> a, std::vector<int> b) {
    A.assign(n + 1, 0);
    B.assign(n + 1, 0);
    memo.clear();
    for (int i = 1; i <= n; ++i) {
        A[i] = a[i];
        B[i] = b[i];
    }
}

long long mincost(int l, int r) {
    if (l >= r) return 0;
    {
        std::unordered_map<long long, long long>::iterator it = memo.find(((long long)l << 32) | (unsigned)r);
        if (it != memo.end()) return it->second;
    }

    S aPos, aNeg, bPos, bNeg;      // keyed by value, grouped by its sign
    std::set<int> aZero, bZero;    // value == 0, any one of them costs 0
    for (int i = l; i <= r; ++i) {
        if (A[i] > 0) aPos.insert(P(A[i], i));
        else if (A[i] < 0) aNeg.insert(P(A[i], i));
        else aZero.insert(i);
        if (B[i] > 0) bPos.insert(P(B[i], i));
        else if (B[i] < 0) bNeg.insert(P(B[i], i));
        else bZero.insert(i);
    }

    long long aMin = A[l], aMax = A[l], bMin = B[l], bMax = B[l];  // extrema of S
    auto del = [&](int i) {
        if (A[i] > 0) aPos.erase(P(A[i], i));
        else if (A[i] < 0) aNeg.erase(P(A[i], i));
        else aZero.erase(i);
        if (B[i] > 0) bPos.erase(P(B[i], i));
        else if (B[i] < 0) bNeg.erase(P(B[i], i));
        else bZero.erase(i);
    };
    del(l);

    long long res = 0;
    for (int step = l + 1; step <= r; ++step) {
        long long best = INF;
        int who = -1;

        // term b_j * phi(a): sign of b_j selects min-a or max-a of S
        if (!bPos.empty()) {
            P p = (aMin >= 0) ? *bPos.begin() : *bPos.rbegin();
            take(p.first * aMin, p.second, best, who);
        }
        if (!bNeg.empty()) {
            P p = (aMax >= 0) ? *bNeg.begin() : *bNeg.rbegin();
            take(p.first * aMax, p.second, best, who);
        }
        if (!bZero.empty()) take(0, *bZero.begin(), best, who);

        // term a_j * phi(b): sign of a_j selects min-b or max-b of S
        if (!aPos.empty()) {
            P p = (bMin >= 0) ? *aPos.begin() : *aPos.rbegin();
            take(p.first * bMin, p.second, best, who);
        }
        if (!aNeg.empty()) {
            P p = (bMax >= 0) ? *aNeg.begin() : *aNeg.rbegin();
            take(p.first * bMax, p.second, best, who);
        }
        if (!aZero.empty()) take(0, *aZero.begin(), best, who);

        res += best;
        aMin = std::min(aMin, A[who]);
        aMax = std::max(aMax, A[who]);
        bMin = std::min(bMin, B[who]);
        bMax = std::max(bMax, B[who]);
        del(who);
    }
    memo[((long long)l << 32) | (unsigned)r] = res;
    return res;
}

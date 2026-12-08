// UOJ #566 【IOI2020】Tickets  --  function-style (grader.cpp provided, NO main)
//
// Model (single-round): one round picks one ticket per colour; the host then
// picks b and pays S = sum |a_i - b|.  min_b S is attained at any median, so
// for even n the round is worth  sum(top n/2 of a) - sum(bottom n/2 of a).
//
// Global: let c_i = #rounds in which colour i sits in the *upper* half.  Then
//   total = sum_i (sum of i's upper tickets) - (sum of i's lower tickets)
//   sum_i c_i = k*n/2,  0 <= c_i <= k.
// For fixed c_i the best tickets are the c_i largest and the k-c_i smallest
// (disjoint since k <= m), so
//   answer = max over {c_i} of sum_i f_i(c_i),  f_i(c)=sum_{j>=m-c} x[i][j] - sum_{j<=k-c-1} x[i][j].
// f_i is concave:  f_i(c+1)-f_i(c) = x[i][m-c-1] + x[i][k-c-1], non-increasing in c.
// Hence the optimum is "take the K=k*n/2 largest marginals" (prefix-closed automatically).
//
// Construction: colour i gets the k-c_i smallest tickets as lows and the c_i
// largest as highs; the k rounds form a circle and each colour owns a cyclic
// arc of length c_i for its highs.  Arcs are laid end to end, total length
// k*n/2 = k*(n/2), so every round is covered exactly n/2 times.

#include "tickets.h"

#include <algorithm>
#include <cstdlib>
#include <vector>

namespace {

struct Marginal {
    long long gain;
    int color;
};

inline bool gain_desc(const Marginal& a, const Marginal& b) { return a.gain > b.gain; }

}  // namespace

long long find_maximum(int k, std::vector<std::vector<int> > x) {
    const int n = (int)x.size();
    if (n < 2 || (n & 1) || n > 1500) abort();  // n even, 2 <= n <= 1500
    const int m = (int)x[0].size();
    if (m < 1 || m > 1500) abort();
    if (k < 1 || k > m) abort();  // 1 <= k <= m
    for (int i = 0; i < n; i++) {
        if ((int)x[i].size() != m) abort();
        for (int j = 1; j < m; j++)
            if (x[i][j] < x[i][j - 1]) abort();  // statement guarantees sorted
    }

    const int half = n / 2;
    const long long K = (long long)k * half;  // total number of "upper" slots

    // base value: every colour contributes f_i(0) = -(x[i][0..k-1])
    long long total = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < k; j++) total -= (long long)x[i][j];

    std::vector<Marginal> marg;
    marg.reserve((size_t)n * (size_t)k);
    for (int i = 0; i < n; i++) {
        for (int c = 0; c < k; c++) {
            Marginal e;
            e.gain = (long long)x[i][m - c - 1] + (long long)x[i][k - c - 1];
            e.color = i;
            marg.push_back(e);
        }
    }

    std::vector<int> need(n, 0);
    if (K > 0) {
        std::nth_element(marg.begin(), marg.begin() + (K - 1), marg.end(), gain_desc);
        const long long thr = marg[K - 1].gain;
        long long used = 0;
        for (size_t p = 0; p < marg.size(); p++) {
            if (marg[p].gain > thr) {
                total += marg[p].gain;
                need[marg[p].color]++;  // non-increasing marginals => prefix closed
                used++;
            }
        }
        long long rest = K - used;  // equal to the number of marginals == thr we may still take
        for (int i = 0; i < n && rest > 0; i++) {
            int c = need[i];
            while (c < k && rest > 0) {
                long long g = (long long)x[i][m - c - 1] + (long long)x[i][k - c - 1];
                if (g != thr) break;  // marginals are non-increasing: once below thr, done
                total += g;
                need[i]++;
                c++;
                rest--;
            }
        }
        if (rest != 0) abort();  // cannot happen: {#marginals >= thr} >= K
    }

    // ---- build the allocation -------------------------------------------------
    std::vector<std::vector<int> > s(n, std::vector<int>(m, -1));
    int ptr = 0;
    for (int i = 0; i < n; i++) {
        const int c = need[i];
        // highs: tickets m-c .. m-1 ; rounds ptr, ptr+1, ... (cyclic)
        for (int t = 0; t < c; t++) {
            const int r = (ptr + t) % k;
            s[i][m - c + t] = r;
        }
        // lows: tickets 0 .. k-c-1 ; the remaining rounds are the complementary arc
        for (int t = 0; t < k - c; t++) {
            const int r = (ptr + c + t) % k;
            s[i][t] = r;
        }
        ptr = (ptr + c) % k;
    }

    allocate_tickets(s);
    return total;
}

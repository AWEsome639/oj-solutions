// Hydro problem 6460 (luogu-P2422 "Good Feelings")
//
// Statement (single test case):
//   Given n days with positive comfort values a[1..n], for an interval [l,r]
//   the comfort is min(a[l..r]) * sum(a[l..r]).  Print the maximum comfort.
//   Constraints: 1 <= n <= 1e5, 1 <= a[i] <= 1e6.
//
// Derivation.
//   1) Let position p be the position of the minimum of the optimal interval
//      [l,r] (break ties arbitrarily).  Then every element of [l,r] is >= a[p].
//   2) Let S(p) be the MAXIMAL interval around p such that every element in
//      S(p) is >= a[p].  Since [l,r] is contained in S(p) and all values are
//      positive, sum(S(p)) >= sum([l,r]) while min(S(p)) = a[p] (p itself is
//      inside and nothing smaller is inside).  Hence
//          a[p] * sum(S(p)) >= min([l,r]) * sum([l,r]),
//      so scanning "maximal span of each p" already contains an optimum, and
//      every such candidate is achievable.  No other interval can do better.
//   3) S(p) = (L[p], R[p]) exclusive, where
//          L[p] = nearest j < p with a[j] <  a[p]   (0 if none)
//          R[p] = nearest j > p with a[j] <  a[p]   (n+1 if none)
//      Both are computed with a monotone increasing stack in O(n).
//
// Strictness is the whole subtlety: "nearest strictly smaller" is obtained by
// popping while (a[top] >= a[i]).  If one pops only while (a[top] > a[i]) the
// span stops at an equal element, equal minima get split into separate small
// spans and the answer is understated (minimal counterexample: n=2, "1 1",
// correct 2, buggy 1).  Both sides therefore use >=, which makes the span
// maximal; equal values simply produce the same (valid) candidate twice.
//
// Complexity: O(n) time, O(n) memory, iterative (no recursion of any depth).
// Answer size: min <= 1e6, sum <= 1e11, product <= 1e17 -> 64-bit integers.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;          // 1 <= n <= 1e5
    vector<long long> a(n + 2, 0), pre(n + 2, 0);
    for (int i = 1; i <= n; ++i) {
        scanf("%lld", &a[i]);                     // 1 <= a[i] <= 1e6
        pre[i] = pre[i - 1] + a[i];               // prefix sums, 64-bit
    }

    vector<int> L(n + 2, 0), R(n + 2, n + 1), st;
    st.reserve(n);

    // Left border: nearest strictly smaller element on the left.
    for (int i = 1; i <= n; ++i) {
        while (!st.empty() && a[st.back()] >= a[i]) st.pop_back();
        L[i] = st.empty() ? 0 : st.back();
        st.push_back(i);
    }

    st.clear();

    // Right border: nearest strictly smaller element on the right.
    for (int i = n; i >= 1; --i) {
        while (!st.empty() && a[st.back()] >= a[i]) st.pop_back();
        R[i] = st.empty() ? n + 1 : st.back();
        st.push_back(i);
    }

    long long ans = 0;
    for (int i = 1; i <= n; ++i) {
        long long sum = pre[R[i] - 1] - pre[L[i]];  // sum over (L[i], R[i])
        long long cand = a[i] * sum;                // a[i] is the min there
        if (cand > ans) ans = cand;
    }

    printf("%lld\n", ans);                          // exactly one line
    return 0;
}

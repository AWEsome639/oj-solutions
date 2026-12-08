// LOJ #2377 "AHOI2013" Differences (cha yi)
// ---------------------------------------------------------------------------
// Task: for a string S of length n, let T_i be the suffix starting at i.
// Compute   sum_{1 <= i < j <= n} ( len(T_i) + len(T_j) - 2*lcp(T_i,T_j) ).
//
// Derivation (kept in source, as required):
//   1) Every suffix T_i appears in exactly (n-1) unordered pairs, hence
//        sum_{i<j} (len(T_i) + len(T_j)) = (n-1) * sum_{i=1..n} (n-i+1)
//                                         = (n-1) * n*(n+1)/2 .
//   2) Build the suffix array sa[0..n-1] and h[k] = lcp(sa[k-1], sa[k])
//      for k = 1..n-1 (h[0] unused). For any i < j in SA order,
//        lcp(T_{sa[i]}, T_{sa[j]}) = min( h[i+1], ..., h[j] ),
//      because the LCP of two suffixes equals the minimum adjacent LCP on
//      the SA interval between them (standard property of the SA + LCP array).
//   3) Therefore
//        sum_{i<j} lcp(T_i,T_j) = sum over all subarrays h[l..r], 1<=l<=r<=n-1,
//                                 of min(h[l..r]).
//   4) Sum of subarray minima is computed in O(n) with a monotonic stack.
//      Each subarray is charged to its RIGHTMOST minimum position i:
//        left[i]  = (previous position with h strictly smaller than h[i]) + 1
//        right[i] = (next position with h smaller-or-equal than h[i]) - 1
//      Then i is the rightmost minimum of exactly
//        (i-left[i]+1) * (right[i]-i+1) subarrays, each contributing h[i].
//      (Proof: for [a,b] charged to i we need h[k] >= h[i] on a<=k<i and
//       h[k] > h[i] on i<k<=b; those are exactly a >= left[i], b <= right[i].
//       Every subarray has a unique rightmost minimum, so the count is exact.)
//   5) Answer = (1) - 2 * (3).
//
// Suffix array: doubling with counting sort (radix) on cyclic shifts of
// S + '\0' (unique minimal sentinel), O(n log n) time, O(n) memory.
// LCP array: Kasai, O(n).
// All arithmetic uses 64-bit: answer <= (n-1)*n*(n+1)/2 ~ 6.25e16 < 2^63.
// Shifts: h <= 18 for n <= 500001, so (1 << h) is never UB (no b >= 32).
// No floating point, no silent clamping.
// Standard I/O (judgeInfo has no fileIo field) -> single plain stdin/stdout.
// ---------------------------------------------------------------------------
#include <cstdio>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>
#include <algorithm>
#include <iostream>
using namespace std;

typedef long long ll;

// Build the suffix array of t (t must end with a unique smallest sentinel,
// e.g. '\0').  Returns all cyclic-shift starts in sorted order; because the
// sentinel is unique and minimal, this is exactly the suffix order.
static void buildSuffixArray(const string &t, vector<int> &sa) {
    int N = (int)t.size();
    vector<int> p(N), c(N), pn(N), cn(N), cnt(max(256, N), 0);

    // Initial counting sort by the first byte.
    for (int i = 0; i < N; i++) cnt[(unsigned char)t[i]]++;
    for (int i = 1; i < 256; i++) cnt[i] += cnt[i - 1];
    for (int i = N - 1; i >= 0; i--) p[--cnt[(unsigned char)t[i]]] = i;

    c[p[0]] = 0;
    int cls = 1;
    for (int i = 1; i < N; i++) {
        if ((unsigned char)t[p[i]] != (unsigned char)t[p[i - 1]]) cls++;
        c[p[i]] = cls - 1;
    }

    for (int h = 0; (1 << h) < N; h++) {
        int sh = 1 << h;
        // pn[i] = start of the length-2*sh substring ending at p[i]+sh-1.
        for (int i = 0; i < N; i++) {
            int v = p[i] - sh;
            if (v < 0) v += N;
            pn[i] = v;
        }
        fill(cnt.begin(), cnt.begin() + cls, 0);
        for (int i = 0; i < N; i++) cnt[c[pn[i]]]++;
        for (int i = 1; i < cls; i++) cnt[i] += cnt[i - 1];
        for (int i = N - 1; i >= 0; i--) p[--cnt[c[pn[i]]]] = pn[i];

        cn[p[0]] = 0;
        int ncls = 1;
        for (int i = 1; i < N; i++) {
            int a1 = c[p[i]], a2 = c[(p[i] + sh) % N];
            int b1 = c[p[i - 1]], b2 = c[(p[i - 1] + sh) % N];
            if (a1 != b1 || a2 != b2) ncls++;
            cn[p[i]] = ncls - 1;
        }
        c.swap(cn);
        cls = ncls;
    }
    sa = p;
}

int main() {
    string s;
    if (!getline(cin, s)) return 0;
    while (!s.empty()) {
        char ch = s[s.size() - 1];
        if (ch == '\r' || ch == '\n' || ch == ' ' || ch == '\t') s.erase(s.size() - 1);
        else break;
    }
    int n = (int)s.size();
    if (n <= 1) { printf("0\n"); return 0; }

    string t = s;
    t.push_back('\0');
    vector<int> p;
    buildSuffixArray(t, p);

    // p[0] is the sentinel position n; the real suffix order is p[1..n].
    vector<int> rank_(n);
    for (int i = 0; i < n; i++) rank_[p[i + 1]] = i;

    // Kasai: lcp[k] = lcp(sa[k-1], sa[k]) for k >= 1, lcp[0] = 0.
    vector<int> lcp(n, 0);
    int k = 0;
    for (int i = 0; i < n; i++) {
        int r = rank_[i];
        if (r == 0) { k = 0; continue; }
        int j = p[r];  // p[0] is sentinel, so sa[r-1] = p[r] for r >= 1
        while (i + k < n && j + k < n && s[i + k] == s[j + k]) k++;
        lcp[r] = k;
        if (k) k--;
    }

    // Sum of minima over all subarrays of lcp[1..n-1].
    int m = n - 1;
    vector<int> leftB(m + 1), rightB(m + 1), st;
    st.reserve(m);
    for (int i = 1; i <= m; i++) {
        while (!st.empty() && lcp[st.back()] >= lcp[i]) st.pop_back();
        leftB[i] = st.empty() ? 1 : st.back() + 1;
        st.push_back(i);
    }
    st.clear();
    for (int i = m; i >= 1; i--) {
        while (!st.empty() && lcp[st.back()] > lcp[i]) st.pop_back();
        rightB[i] = st.empty() ? m : st.back() - 1;
        st.push_back(i);
    }

    ll lcpSum = 0;
    for (int i = 1; i <= m; i++) {
        ll cntL = (ll)(i - leftB[i] + 1);
        ll cntR = (ll)(rightB[i] - i + 1);
        lcpSum += (ll)lcp[i] * cntL * cntR;
    }

    ll totalLen = (ll)(n - 1) * n * (n + 1) / 2;
    printf("%lld\n", totalLen - 2 * lcpSum);
    return 0;
}

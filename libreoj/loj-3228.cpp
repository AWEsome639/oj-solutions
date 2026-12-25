#include <bits/stdc++.h>
using namespace std;

// LOJ 3228 / USACO 2019 December Platinum "Tree Depth"
// For every permutation a[1..N] of 1..N with exactly K inversions, build the
// min-Cartesian tree (generate(l,r): root = argmin of a[l..r], recurse left/right).
// Let d_i(a) be the depth of position i (root depth 1).  Output for each i:
//   sum over all permutations a with inv(a)=K of d_i(a)  (mod M).
//
// Key facts (public editorial, e.g. autoint's cnblogs writeup; implementation
// rewritten with sliding-window polynomial multiplication/division):
// 1) depth_i = number of ancestors j of i (including j=i).  In the Cartesian
//    tree of a, j is an ancestor of i iff a_j = min{a_k : min(i,j)<=k<=max(i,j)}.
// 2) Number of permutations of length N with K inversions is the coefficient of
//    q^K in the Mahonian polynomial P(q)=prod_{d=1}^{N-1}(1+q+...+q^d).
//    Hence the j=i term contributes [q^K]P to every position i.
// 3) Fix a distance d=|i-j|>=1.  Build the relative order of positions by
//    inserting them one by one starting from i and moving outwards; the
//    inversion generating function factors per inserted position.
//    - j = i-d (j to the left of i): j is ancestor of i iff a_j is the minimum
//      of the d+1 positions j..i.  Removing the factor (1+q+...+q^d)
//      corresponding to these d+1 positions gives the generating polynomial
//      G_d(q) = P(q)/(1+q+...+q^d); the number of valid permutations with K
//      inversions is [q^K]G_d.
//    - j = i+d (j to the right of i): j is ancestor of i iff a_j is minimum of
//      j-d..j (d+1 positions).  In the insertion order these positions force a
//      fixed contribution of d inversions first; the remaining generating
//      polynomial is again G_d(q), so the count is [q^{K-d}]G_d.
// 4) Therefore:
//      ans[i] = [q^K]P
//             + sum_{d=1}^{i-1} [q^K] G_d
//             + sum_{d=1}^{N-i} [q^{K-d}] G_d.
// All computations are modulo M (not necessarily NTT-friendly).
//
// Sliding windows: multiplying by (1+...+q^d) and dividing by it (constant
// term 1) both take O(K) per d using prefix/sum windows; total O(NK), well
// within limits for N<=300, K<=N(N-1)/2<=44850.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N, K;
    long long M;
    if (!(cin >> N >> K >> M)) return 0;
    // Build F(q) = P(q) truncated to degree K.
    vector<long long> F(K + 1, 0), nf(K + 1, 0);
    F[0] = 1 % M;
    for (int d = 1; d <= N - 1; ++d) {
        long long win = 0;
        for (int i = 0; i <= K; ++i) {
            win += F[i];
            if (win >= M) win -= M;
            if (i - d - 1 >= 0) {
                win -= F[i - d - 1];
                if (win < 0) win += M;
            }
            nf[i] = win;
        }
        F.swap(nf);
    }
    long long base = F[K];
    vector<long long> ans(N + 1, base);
    vector<long long> G(K + 1, 0);
    for (int d = 1; d <= N - 1; ++d) {
        // G = F / (1+q+...+q^d), truncated to degree K.
        // F[i] = G[i] + G[i-1] + ... + G[i-d].
        long long win = 0; // G[max(0,i-d)] + ... + G[i-1]
        for (int i = 0; i <= K; ++i) {
            long long gi = F[i] - win;
            if (gi < 0) gi += M;
            G[i] = gi;
            win += gi;
            if (win >= M) win -= M;
            if (i - d >= 0) {
                win -= G[i - d];
                if (win < 0) win += M;
            }
        }
        long long cLeft = G[K];
        for (int i = 1; i <= N; ++i) {
            if (i - d >= 1) {
                ans[i] += cLeft;
                if (ans[i] >= M) ans[i] -= M;
            }
            if (i + d <= N && K >= d) {
                ans[i] += G[K - d];
                if (ans[i] >= M) ans[i] -= M;
            }
        }
    }
    for (int i = 1; i <= N; ++i) {
        if (i > 1) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
    return 0;
}

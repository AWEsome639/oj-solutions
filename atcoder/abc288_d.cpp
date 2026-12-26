#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;
    vector<long long> A(N + 1);
    for (int i = 1; i <= N; i++) cin >> A[i];

    // Precompute prefix sums of A
    vector<long long> pref(N + 1, 0);
    for (int i = 1; i <= N; i++) pref[i] = pref[i - 1] + A[i];

    // For each residue class mod K, build prefix sums of A over that class
    // We need to answer: for subarray [l, r], is it good?
    //
    // Key insight: The operation adds c to K consecutive elements.
    // Think of it as: we can add any multiple of the "window" vector.
    // The reachable set from X is X + span of window vectors.
    // We want 0 in X + span, i.e., X in span.
    //
    // Equivalently, consider the difference array D of X (length n-1):
    // D_i = X_{i+1} - X_i for i = 1..n-1.
    // Adding c to window [i, i+K-1] changes D as follows:
    //   D_{i-1} += c (if i > 1), D_{i+K-1} -= c (if i+K-1 < n), and D_{i+K-1}... wait
    // Actually: adding c to X_i..X_{i+K-1}:
    //   D_{i-1} = X_i - X_{i-1} increases by c (if i > 1)
    //   D_{i+K-1} = X_{i+K} - X_{i+K-1} decreases by c (if i+K-1 < n)
    //   All other D_j unchanged.
    // So each operation changes exactly two entries of D (or one if at boundary).
    //
    // But a cleaner approach: use the "K-th order difference" or the invariant.
    //
    // Standard approach for this problem (from AtCoder):
    // Define B_i = A_i for i = 1..N.
    // For each residue r = 0..K-1, consider the subsequence of A at positions
    // r+1, r+1+K, r+1+2K, ... (1-indexed).
    // The condition for [l, r] to be good is that for each residue class,
    // the "alternating sum" or rather the sum of elements in that class
    // within [l, r] must be 0? No, that's not right.
    //
    // Let's think more carefully.
    // Let n = r - l + 1. We have positions l, l+1, ..., r.
    // Operation: choose i in [l, r-K+1], add c to A_i..A_{i+K-1}.
    //
    // Consider the linear system. We have n variables (the values) and
    // we want to express X as a linear combination of window vectors.
    // Window vectors: v_i has 1's in positions i..i+K-1 (relative to l).
    // There are n-K+1 such vectors.
    //
    // The span of {v_1, ..., v_{n-K+1}} in R^n.
    // We want to know if X is in this span.
    //
    // The orthogonal complement: vectors w such that w . v_i = 0 for all i.
    // w . v_i = w_i + w_{i+1} + ... + w_{i+K-1} = 0 for all i = 1..n-K+1.
    // This means the sum of any K consecutive entries of w is 0.
    // So w_{i+K} = -w_i - w_{i+1} - ... - w_{i+K-1} + w_i ... wait
    // From sum_{j=i}^{i+K-1} w_j = 0 and sum_{j=i+1}^{i+K} w_j = 0,
    // we get w_i = w_{i+K}.
    // So w is periodic with period K, and the sum of any K consecutive is 0,
    // which means the sum of one period is 0.
    // So w is determined by w_1, ..., w_K with sum = 0, and w_{i+K} = w_i.
    // But we also need w to be defined on positions 1..n.
    // The dimension of the orthogonal complement is K-1 (since sum of w_1..w_K = 0).
    //
    // So X is in the span iff X . w = 0 for all such w.
    // X . w = sum_{j=1}^{n} X_j w_j = 0 for all w with w periodic period K, sum of period = 0.
    //
    // Let's write w_j = w_{((j-1) mod K) + 1}.
    // X . w = sum_{r=1}^{K} w_r * (sum of X_j over j with j ≡ r mod K).
    // Let S_r = sum of X_j over j ≡ r (mod K), j in 1..n.
    // Then X . w = sum_{r=1}^{K} w_r S_r.
    // We need this = 0 for all w with sum w_r = 0.
    // This holds iff S_1 = S_2 = ... = S_K.
    //
    // So the condition is: for each residue class mod K (relative to the start l),
    // the sum of elements in that class within [l, r] must be equal.
    //
    // Wait, but the residues are relative to position l (the start of the subarray).
    // So for subarray starting at l, position l+j (j=0..n-1) has residue j mod K.
    // S_r = sum of A_{l+j} for j ≡ r-1 (mod K), j = 0..n-1.
    //
    // So we need S_0 = S_1 = ... = S_{K-1} where S_r = sum of A_{l+j} for j ≡ r (mod K).
    //
    // Equivalently, S_0 - S_1 = 0, S_1 - S_2 = 0, etc.
    //
    // Let's define for each position i, and each residue r = 0..K-1,
    // the prefix sum of A at positions ≡ r (mod K) up to i.
    // But the residue is relative to l, not absolute.
    //
    // Let's re-index. For subarray [l, r], let n = r-l+1.
    // Position l+j (j=0..n-1) has "local residue" j mod K.
    // S_r = sum_{j=0, j≡r (mod K)}^{n-1} A_{l+j}.
    //
    // We need S_0 = S_1 = ... = S_{K-1}.
    //
    // Let's define prefix sums for each absolute residue class.
    // Let P_r(i) = sum of A_j for j = 1..i, j ≡ r (mod K) (absolute residue).
    // Then S_r (local) = sum of A_{l+j} for j ≡ r (mod K), j=0..n-1.
    // l+j ≡ l+r (mod K) when j ≡ r (mod K).
    // So S_r = P_{(l+r) mod K}(r) - P_{(l+r) mod K}(l-1).
    //
    // We need S_0 = S_1 = ... = S_{K-1}.
    // S_0 = P_{l mod K}(r) - P_{l mod K}(l-1)
    // S_1 = P_{(l+1) mod K}(r) - P_{(l+1) mod K}(l-1)
    // ...
    //
    // So we need for all r, s: S_r = S_s.
    // Equivalently, S_r - S_{r+1} = 0 for r = 0..K-2.
    //
    // Let's define T_r = P_{(l+r) mod K}(r) - P_{(l+r) mod K}(l-1).
    // We need T_0 = T_1 = ... = T_{K-1}.
    //
    // This is K-1 conditions. We can check them all.
    //
    // But we need to do this fast for Q queries.
    // For each query, we need to compute K values T_r and check they're equal.
    // Each T_r requires two prefix sum lookups, so O(K) per query.
    // Total O(QK) = 2e5 * 10 = 2e6, which is fine.
    //
    // Let's implement this.
    //
    // Precompute P_r(i) for r = 0..K-1, i = 0..N.
    // P_r(0) = 0.
    // P_r(i) = P_r(i-1) + (i % K == r ? A_i : 0).
    //
    // Note: we use 1-indexed positions. i % K gives residue in 0..K-1.
    // For i = K, i % K = 0. So residue 0 corresponds to positions K, 2K, 3K, ...
    // Residue 1 corresponds to positions 1, K+1, 2K+1, ...
    // This is fine.

    vector<vector<long long>> P(K, vector<long long>(N + 1, 0));
    for (int i = 1; i <= N; i++) {
        int r = i % K;
        for (int j = 0; j < K; j++) {
            P[j][i] = P[j][i - 1];
        }
        P[r][i] += A[i];
    }

    int Q;
    cin >> Q;
    while (Q--) {
        int l, r;
        cin >> l >> r;
        // Compute T_r for r = 0..K-1
        // T_r = P_{(l+r) mod K}(r) - P_{(l+r) mod K}(l-1)
        long long first = -1;
        bool ok = true;
        for (int rr = 0; rr < K; rr++) {
            int cls = (l + rr) % K;
            long long val = P[cls][r] - P[cls][l - 1];
            if (rr == 0) first = val;
            else if (val != first) { ok = false; break; }
        }
        cout << (ok ? "Yes" : "No") << "\n";
    }

    return 0;
}

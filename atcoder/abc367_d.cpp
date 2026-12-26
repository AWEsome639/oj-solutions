#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long long M;
    cin >> N >> M;
    vector<long long> A(N);
    for (int i = 0; i < N; i++) {
        cin >> A[i];
    }

    // Compute prefix sums modulo M: P[0] = 0, P[i] = (A_0 + ... + A_{i-1}) % M
    // The clockwise distance from s to t (1-indexed) is (P[t] - P[s]) mod M
    // We need (P[t] - P[s]) % M == 0, i.e., P[t] == P[s] (mod M), with s != t.
    vector<long long> P(N + 1, 0);
    for (int i = 0; i < N; i++) {
        P[i + 1] = (P[i] + A[i]) % M;
    }

    // Count pairs (s, t) with s != t and P[s] == P[t].
    // Note: s and t range over 1..N, so we look at P[1..N].
    // But careful: the distance from s to t clockwise is P[t] - P[s] mod M
    // where P is the prefix sum of A_1..A_{N} (1-indexed).
    // Actually with 0-indexed arrays: P[i] = sum of A[0..i-1] mod M.
    // Distance from rest area s (1-indexed) to t (1-indexed) clockwise:
    //   if s < t: sum A[s-1..t-2] = P[t-1] - P[s-1]
    //   if s > t: sum A[s-1..N-1] + A[0..t-2] = (P[N] - P[s-1]) + P[t-1]
    // In both cases: (P[t-1] - P[s-1]) mod M.
    // So we need P[t-1] == P[s-1] mod M with s != t, i.e., indices 0..N-1 of P.
    // Wait, let me re-derive more carefully.

    // Let S[i] = sum of A[0] + A[1] + ... + A[i-1] for i = 0..N (S[0] = 0).
    // Clockwise distance from rest area s to rest area t (1-indexed):
    //   If s < t: A[s-1] + A[s] + ... + A[t-2] = S[t-1] - S[s-1]
    //   If s > t: A[s-1] + ... + A[N-1] + A[0] + ... + A[t-2] = (S[N] - S[s-1]) + S[t-1]
    //   = S[N] + S[t-1] - S[s-1]
    // In both cases, distance mod M = (S[t-1] - S[s-1]) mod M (since S[N] mod M is a constant
    // but wait, in the s > t case it's S[N] + S[t-1] - S[s-1], not just S[t-1] - S[s-1]).
    //
    // Hmm, that's not the same. Let me reconsider.
    //
    // Actually, the clockwise distance from s to t is always the sum of A going clockwise from s to t.
    // Define cumulative sum C[i] = A[0] + A[1] + ... + A[i-1] for i = 0..N.
    // Then clockwise distance from s to t:
    //   if s <= t: C[t] - C[s]  (where C is 0-indexed on rest areas: C[i] = sum A[0..i-1])
    //   Wait, rest area s is at position C[s-1] from rest area 1 going clockwise.
    //   Let me use 0-indexed rest areas: rest area i (0-indexed) is at cumulative position C[i] = sum A[0..i-1].
    //   Clockwise distance from rest area i to rest area j (0-indexed, i != j):
    //     if i < j: C[j] - C[i]
    //     if i > j: (C[N] - C[i]) + C[j] = C[N] + C[j] - C[i]
    //   In both cases: (C[j] - C[i]) mod C[N]... no, that's not right either.
    //
    //   Actually, the clockwise distance is always (C[j] - C[i]) mod total, but we want it mod M.
    //   (C[j] - C[i]) mod M:
    //     if i < j: (C[j] - C[i]) mod M
    //     if i > j: (C[N] + C[j] - C[i]) mod M
    //   These are different unless C[N] mod M == 0.
    //
    //   Hmm wait. Let me re-read the problem. "The minimum number of steps required to walk
    //   clockwise from rest area s to rest area t (s != t) is a multiple of M."
    //   The minimum number of steps clockwise from s to t is just the clockwise distance,
    //   which is the sum of A going clockwise from s to t.
    //
    //   So for 0-indexed i, j (i != j), clockwise distance = (C[j] - C[i] + C[N]) % C[N]... no.
    //   Let's just say: clockwise distance from i to j = (C[j] - C[i]) if j > i, else C[N] - C[i] + C[j].
    //   Equivalently: (C[j] - C[i] + C[N]) % C[N]... but C[N] is the total, and the distance is always
    //   in (0, C[N]), so it's (C[j] - C[i] + C[N]) % C[N] but that gives 0 when i == j.
    //   For i != j, it's fine.
    //
    //   We need this distance mod M == 0.
    //   Case i < j: (C[j] - C[i]) % M == 0, i.e., C[j] % M == C[i] % M.
    //   Case i > j: (C[N] - C[i] + C[j]) % M == 0, i.e., (C[j] - C[i] + C[N]) % M == 0,
    //     i.e., (C[j] + C[N]) % M == C[i] % M.
    //
    //   So we need to count:
    //   - Pairs (i, j) with i < j and C[i] % M == C[j] % M
    //   - Pairs (i, j) with i > j and (C[j] + C[N]) % M == C[i] % M
    //
    //   For the second case, let D[i] = C[i] % M. Then we need D[i] == (D[j] + C[N] % M) % M
    //   with i > j. Let T = C[N] % M. Then D[i] == (D[j] + T) % M.
    //
    //   So:
    //   Count1 = number of pairs (i, j), i < j, D[i] == D[j]
    //   Count2 = number of pairs (i, j), i > j, D[i] == (D[j] + T) % M
    //   Answer = Count1 + Count2.

    // Compute D[i] = C[i] % M for i = 0..N-1 (rest areas 0..N-1).
    // C[0] = 0, C[i] = A[0] + ... + A[i-1].
    vector<long long> D(N);
    long long cum = 0;
    for (int i = 0; i < N; i++) {
        D[i] = cum % M;
        cum += A[i];
    }
    long long T = cum % M; // C[N] % M

    // Count1: pairs (i, j) with i < j and D[i] == D[j].
    // For each residue value v, if there are cnt[v] indices with D[i] == v,
    // then Count1 = sum over v of C(cnt[v], 2).
    unordered_map<long long, long long> freq;
    for (int i = 0; i < N; i++) {
        freq[D[i]]++;
    }
    long long count1 = 0;
    for (auto& p : freq) {
        long long c = p.second;
        count1 += c * (c - 1) / 2;
    }

    // Count2: pairs (i, j) with i > j and D[i] == (D[j] + T) % M.
    // For each j, we need to count i > j with D[i] == (D[j] + T) % M.
    // Equivalently, for each i, count j < i with D[j] == (D[i] - T + M) % M.
    // Let's iterate i from 0 to N-1, maintaining a frequency map of D[j] for j < i.
    // For each i, add freq[(D[i] - T + M) % M] to count2, then increment freq[D[i]].
    //
    // But wait, we need to be careful: if T == 0, then Count2 counts pairs (i, j) with i > j
    // and D[i] == D[j], which is the same as Count1. That's fine, they're different cases
    // (i < j vs i > j), so we just add them.
    //
    // Actually, let me reconsider. Count1 counts pairs with i < j. Count2 counts pairs with i > j.
    // Together they count all ordered pairs (i, j) with i != j satisfying the respective conditions.
    // But the conditions are different! Count1: D[i] == D[j]. Count2: D[i] == (D[j] + T) % M.
    // These are different conditions unless T == 0.
    //
    // So the answer is Count1 + Count2 where Count2 uses the shifted condition.

    unordered_map<long long, long long> freq2;
    long long count2 = 0;
    for (int i = 0; i < N; i++) {
        long long target = (D[i] - T % M + M) % M;
        auto it = freq2.find(target);
        if (it != freq2.end()) {
            count2 += it->second;
        }
        freq2[D[i]]++;
    }

    cout << count1 + count2 << "\n";

    return 0;
}

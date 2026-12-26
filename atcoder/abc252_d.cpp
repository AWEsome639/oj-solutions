#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) cin >> A[i];

    // Count total triples C(N,3) minus triples with at least two equal values.
    // A triple is bad if not all three are distinct, i.e. at least two equal.
    // Count bad triples: triples with exactly two equal + triples with all three equal.
    // For each value v with frequency f:
    //   triples with exactly two v's: C(f,2) * (N - f)
    //   triples with three v's: C(f,3)
    // But this counts each bad triple exactly once? No: a triple with two equal values
    // (say two v's and one w) is counted once in v's C(f,2)*(N-f). Good.
    // A triple with all three equal is counted in C(f,3). Good.
    // However, a triple with two v's and one w is counted only under v. Correct.
    // But wait: C(f,2)*(N-f) counts triples with exactly two v's and one other.
    // Sum over v of C(f,2)*(N-f) counts each "two equal" triple exactly once.
    // Sum over v of C(f,3) counts each "three equal" triple exactly once.
    // So bad = sum_v [C(f,2)*(N-f) + C(f,3)].
    // Answer = C(N,3) - bad.

    // But careful: C(f,2)*(N-f) counts triples with two v's and one non-v.
    // That's exactly the "two equal" case. Good.

    // Alternative simpler: answer = total - sum over v of (bad triples involving v as the repeated value).
    // Let's just compute directly.

    // Actually simpler approach: count good triples directly by iterating j as middle.
    // For each j, number of i<j with A_i != A_j times number of k>j with A_k != A_j,
    // minus those where A_i == A_k (since then not all distinct).
    // That's more complex. Let's use the subtraction method.

    // Compute frequencies.
    const int MAXV = 200001;
    vector<long long> freq(MAXV, 0);
    for (int x : A) freq[x]++;

    long long total = (long long)N * (N - 1) * (N - 2) / 6;
    long long bad = 0;
    for (int v = 0; v < MAXV; ++v) {
        long long f = freq[v];
        if (f >= 2) {
            bad += f * (f - 1) / 2 * (N - f);
        }
        if (f >= 3) {
            bad += f * (f - 1) * (f - 2) / 6;
        }
    }

    cout << total - bad << "\n";
    return 0;
}

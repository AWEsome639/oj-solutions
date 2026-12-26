#include <bits/stdc++.h>
using namespace std;

// Limits: N,M,L <= 100 so there are at most 100^3 = 1e6 sums.
// 1e6 ints take about 4 MB; sort+unique is O(1e6 log 1e6), and each of the
// Q <= 2e5 queries costs one binary search (about 20 comparisons).
// Max sum is 3*10^8 which fits easily in int and in long long.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, L, Q;
    if (!(cin >> N)) return 0;
    vector<int> A(N), B, C;
    for (int i = 0; i < N; ++i) cin >> A[i];
    cin >> M;
    B.resize(M);
    for (int i = 0; i < M; ++i) cin >> B[i];
    cin >> L;
    C.resize(L);
    for (int i = 0; i < L; ++i) cin >> C[i];

    vector<int> sums;
    sums.reserve((size_t)N * M * L);
    for (int a : A)
        for (int b : B)
            for (int c : C)
                sums.push_back(a + b + c);  // <= 3e8, no int overflow
    sort(sums.begin(), sums.end());
    sums.erase(unique(sums.begin(), sums.end()), sums.end());

    cin >> Q;
    for (int i = 0; i < Q; ++i) {
        long long x;
        cin >> x;
        bool ok = binary_search(sums.begin(), sums.end(), (int)x);
        cout << (ok ? "Yes" : "No") << '\n';
    }
    return 0;
}

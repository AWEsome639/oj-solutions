#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> L(N), R(N);
    for (int i = 0; i < N; ++i) cin >> L[i] >> R[i];
    sort(L.begin(), L.end());
    sort(R.begin(), R.end());
    // Count disjoint pairs: for each L_j, intervals with R_i < L_j.
    // Closed intervals touching at an endpoint are intersecting, so strict <.
    // Each disjoint pair is counted exactly once (left interval's R < right L).
    long long nonIntersecting = 0;
    int p = 0;
    for (int j = 0; j < N; ++j) {
        while (p < N && R[p] < L[j]) ++p;
        nonIntersecting += p;
    }
    long long total = 1LL * N * (N - 1) / 2;
    cout << total - nonIntersecting << '\n';
    return 0;
}

#include <bits/stdc++.h>
using namespace std;

// ABC361 C: remove exactly K elements to minimize max(B)-min(B).
// After sorting A, an optimal remaining subset of N-K elements can be taken
// as a contiguous block of the sorted array: replacing any kept element by
// a value between the kept minimum and maximum cannot enlarge the range.
// Hence try every window of length N-K in sorted order (there are K+1).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    cin >> N >> K;
    vector<long long> A(N);
    for (int i = 0; i < N; ++i) cin >> A[i];
    sort(A.begin(), A.end());
    int keep = N - K;
    long long ans = A[keep - 1] - A[0];
    for (int l = 1; l + keep - 1 < N; ++l) {
        ans = min(ans, A[l + keep - 1] - A[l]);
    }
    cout << ans << '\n';
    return 0;
}

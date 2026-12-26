#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    long long D;
    if (!(cin >> N >> M >> D)) return 0;
    vector<long long> A(N), B(M);
    for (int i = 0; i < N; ++i) cin >> A[i];
    for (int i = 0; i < M; ++i) cin >> B[i];
    sort(B.begin(), B.end());
    long long ans = -1;
    for (int i = 0; i < N; ++i) {
        // Best partner is the largest B_j <= A_i + D; it is valid iff it is >= A_i - D.
        auto it = upper_bound(B.begin(), B.end(), A[i] + D);
        if (it != B.begin()) {
            --it;
            if (*it >= A[i] - D) ans = max(ans, A[i] + *it);
        }
    }
    cout << ans << '\n';
    return 0;
}

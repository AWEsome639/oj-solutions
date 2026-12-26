#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;
    vector<long long> A(N);
    for (int i = 0; i < N; i++) {
        cin >> A[i];
    }
    sort(A.begin(), A.end());

    vector<long long> prefix(N + 1, 0);
    for (int i = 0; i < N; i++) {
        prefix[i + 1] = prefix[i] + A[i];
    }

    while (Q--) {
        long long X;
        cin >> X;
        int idx = lower_bound(A.begin(), A.end(), X) - A.begin();
        long long leftSum = prefix[idx];
        long long rightSum = prefix[N] - leftSum;
        long long ans = X * idx - leftSum + (rightSum - X * (N - idx));
        cout << ans << "\n";
    }

    return 0;
}

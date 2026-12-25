#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Read N and Q
    int N, Q;
    cin >> N >> Q;

    // Read heights
    vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    // Sort heights for binary search
    sort(A.begin(), A.end());

    // For each query, output the answer
    for (int i = 0; i < Q; ++i) {
        int x;
        cin >> x;
        // lower_bound returns iterator to first element >= x
        auto it = lower_bound(A.begin(), A.end(), x);
        int cnt = A.end() - it;
        cout << cnt << '\n';
    }

    return 0;
}

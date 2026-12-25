#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(0);

    // Read input
    int N, M;
    long long K;
    cin >> N >> M >> K;
    vector<long long> A(N + 1, 0); // prefix sum, A[0]=0
    vector<long long> B(M + 1, 0); // prefix sum, B[0]=0

    for (int i = 1; i <= N; ++i) {
        long long x;
        cin >> x;
        A[i] = A[i - 1] + x;
    }
    for (int i = 1; i <= M; ++i) {
        long long x;
        cin >> x;
        B[i] = B[i - 1] + x;
    }

    int ans = 0;
    int j = M;
    // For each possible number of books taken from A (i)
    for (int i = 0; i <= N; ++i) {
        if (A[i] > K) break;
        // Find max j such that A[i] + B[j] <= K
        while (j > 0 && A[i] + B[j] > K) {
            --j;
        }
        if (A[i] + B[j] <= K) {
            ans = max(ans, i + j);
        }
    }
    cout << ans << '\n';
    return 0;
}

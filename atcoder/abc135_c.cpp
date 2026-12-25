#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(0);

    // Read input
    int N;
    cin >> N;
    vector<long long> A(N + 1), B(N);
    for (int i = 0; i <= N; ++i) cin >> A[i];
    for (int i = 0; i < N; ++i) cin >> B[i];

    long long ans = 0;
    for (int i = 0; i < N; ++i) {
        // First, hero defeats as many as possible in town i
        long long defeat_in_i = min(A[i], B[i]);
        ans += defeat_in_i;
        A[i] -= defeat_in_i;
        B[i] -= defeat_in_i;

        // Then, hero defeats as many as possible in town i+1
        long long defeat_in_ip1 = min(A[i+1], B[i]);
        ans += defeat_in_ip1;
        A[i+1] -= defeat_in_ip1;
        // B[i] -= defeat_in_ip1; // Not needed, as B[i] is not used further
    }

    cout << ans << '\n';
    return 0;
}

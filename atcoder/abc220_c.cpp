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
    vector<long long> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    long long X;
    cin >> X;

    // Compute sum of one cycle
    long long sumA = 0;
    for (int i = 0; i < N; ++i) {
        sumA += A[i];
    }

    // Compute how many full cycles we can take without exceeding X
    long long cycles = X / sumA;
    long long total_sum = cycles * sumA;
    long long k = cycles * N;

    // Add elements one by one until sum exceeds X
    for (int i = 0; i < N; ++i) {
        total_sum += A[i];
        ++k;
        if (total_sum > X) {
            cout << k << '\n';
            return 0;
        }
    }

    // Should not reach here as B is infinite
    return 0;
}

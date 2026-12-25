#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Read input
    int N;
    long long L, R;
    cin >> N >> L >> R;
    vector<long long> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    // For each A_i, clamp it to [L, R]
    for (int i = 0; i < N; ++i) {
        long long x = A[i];
        if (x < L) x = L;
        else if (x > R) x = R;
        cout << x << (i == N - 1 ? '\n' : ' ');
    }

    return 0;
}

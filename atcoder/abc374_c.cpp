#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input
    int N;
    cin >> N;
    vector<int> K(N);
    for (int i = 0; i < N; ++i) {
        cin >> K[i];
    }

    // Total number of people
    long long total = 0;
    for (int i = 0; i < N; ++i) total += K[i];

    // Initialize answer with a large value
    long long ans = LLONG_MAX;

    // Enumerate all possible assignments (except all in one group)
    // Use bitmask: 0 means group B, 1 means group A
    // Exclude all 0s and all 1s (i.e., i from 1 to (1<<N)-2)
    for (int mask = 1; mask < (1 << N) - 1; ++mask) {
        long long sumA = 0;
        for (int j = 0; j < N; ++j) {
            if (mask & (1 << j)) sumA += K[j];
        }
        long long sumB = total - sumA;
        long long cur = max(sumA, sumB);
        if (cur < ans) ans = cur;
    }

    // Output the answer
    cout << ans << endl;
    return 0;
}

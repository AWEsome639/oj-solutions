#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input
    int N, K;
    cin >> N >> K;

    // Variable to store the answer
    double ans = 0.0;

    // For each possible initial die roll
    for (int i = 1; i <= N; ++i) {
        // If i >= K, win immediately
        if (i >= K) {
            ans += 1.0 / N;
        } else {
            // Need to double until reaching at least K
            // Find minimal t such that i * 2^t >= K
            int t = 0;
            int64_t val = i;
            while (val < K) {
                val <<= 1; // Multiply by 2
                ++t;
            }
            // Probability for this i is (1/N) * (1/2)^t
            ans += (1.0 / N) * pow(0.5, t);
        }
    }

    // Output with sufficient precision
    cout << fixed << setprecision(12) << ans << endl;
    return 0;
}

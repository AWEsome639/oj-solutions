#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(0);

    // Read N and K
    int N, K;
    cin >> N >> K;

    // Read heights
    vector<int> h(N);
    for (int i = 0; i < N; ++i) {
        cin >> h[i];
    }

    // Sort the heights
    sort(h.begin(), h.end());

    // Initialize the answer with a large value
    int ans = INT_MAX;

    // Slide a window of size K and compute the difference
    for (int i = 0; i <= N - K; ++i) {
        int diff = h[i + K - 1] - h[i];
        if (diff < ans) ans = diff;
    }

    // Output the answer
    cout << ans << '\n';

    return 0;
}

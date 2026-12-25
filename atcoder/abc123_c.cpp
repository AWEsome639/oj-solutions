#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(0);

    // Read input
    long long N, A, B, C, D, E;
    cin >> N >> A >> B >> C >> D >> E;

    // Find the bottleneck capacity
    long long bottleneck = min({A, B, C, D, E});

    // The minimal time is (N + bottleneck - 1) / bottleneck + 4
    // +4 because there are 5 segments, and the first batch needs 4 more minutes to reach city 6
    long long ans = (N + bottleneck - 1) / bottleneck + 4;

    cout << ans << '\n';
    return 0;
}

#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(0);

    // Read N and D
    int N, D;
    cin >> N >> D;

    // Precompute D squared
    long long D2 = 1LL * D * D;

    int count = 0;
    for (int i = 0; i < N; ++i) {
        int x, y;
        cin >> x >> y;
        // Compute squared distance from origin
        long long dist2 = 1LL * x * x + 1LL * y * y;
        if (dist2 <= D2) {
            ++count;
        }
    }

    // Output the answer
    cout << count << '\n';
    return 0;
}

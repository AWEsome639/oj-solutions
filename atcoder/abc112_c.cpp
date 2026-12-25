#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read number of observations
    int N;
    cin >> N;
    vector<int> x(N), y(N), h(N);
    for (int i = 0; i < N; ++i) {
        cin >> x[i] >> y[i] >> h[i];
    }

    // Try all possible center coordinates (cx, cy)
    for (int cx = 0; cx <= 100; ++cx) {
        for (int cy = 0; cy <= 100; ++cy) {
            // Find a point with h_i > 0 to determine H
            int H = -1;
            for (int i = 0; i < N; ++i) {
                if (h[i] > 0) {
                    H = h[i] + abs(x[i] - cx) + abs(y[i] - cy);
                    break;
                }
            }
            if (H == -1) continue; // No positive h_i, skip

            // Check if this (cx, cy, H) fits all observations
            bool ok = true;
            for (int i = 0; i < N; ++i) {
                int expected = max(H - abs(x[i] - cx) - abs(y[i] - cy), 0);
                if (expected != h[i]) {
                    ok = false;
                    break;
                }
            }
            if (ok) {
                cout << cx << " " << cy << " " << H << endl;
                return 0;
            }
        }
    }
    return 0;
}

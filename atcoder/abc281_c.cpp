#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Read input
    int N;
    long long T;
    cin >> N >> T;
    vector<long long> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    // Compute total duration of one loop
    long long total = 0;
    for (int i = 0; i < N; ++i) {
        total += A[i];
    }

    // Find time within the current loop
    long long t = T % total;

    // Find which song is playing at time t
    // and how many seconds have passed since the start of that song
    long long sum = 0;
    for (int i = 0; i < N; ++i) {
        if (sum + A[i] > t) {
            // Song i+1 is playing, t - sum seconds have passed
            cout << (i + 1) << " " << (t - sum) << "\n";
            return 0;
        }
        sum += A[i];
    }

    // Should never reach here due to problem constraints
    return 0;
}

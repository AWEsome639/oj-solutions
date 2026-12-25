#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input
    int N, K;
    cin >> N >> K;
    vector<int> x(N);
    for (int i = 0; i < N; ++i) cin >> x[i];

    // For each ball, choose the robot (A or B) that gives minimal distance
    // Type-A robot at (0, i): distance = 2 * abs(x_i - 0) = 2 * x_i
    // Type-B robot at (K, i): distance = 2 * abs(x_i - K) = 2 * (K - x_i)
    int total = 0;
    for (int i = 0; i < N; ++i) {
        int distA = 2 * x[i];
        int distB = 2 * (K - x[i]);
        total += min(distA, distB);
    }
    cout << total << endl;
    return 0;
}

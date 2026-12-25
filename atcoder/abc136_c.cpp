#include <bits/stdc++.h>
// Simple solution for the non-decreasing heights problem
// For each square, we can decrease its height by at most 1 or do nothing
// We process from left to right, greedily decrease if needed

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<long long> H(N);
    for (int i = 0; i < N; ++i) {
        cin >> H[i];
    }
    // Process from right to left
    for (int i = N - 2; i >= 0; --i) {
        // If H[i] > H[i+1], we must decrease H[i] by 1
        if (H[i] > H[i+1]) {
            H[i]--;
        }
        // After decreasing, if still H[i] > H[i+1], impossible
        if (H[i] > H[i+1]) {
            cout << "No" << endl;
            return 0;
        }
    }
    cout << "Yes" << endl;
    return 0;
}

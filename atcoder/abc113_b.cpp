#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, T, A;
    cin >> N >> T >> A;
    vector<int> H(N);
    for (int i = 0; i < N; ++i) {
        cin >> H[i];
    }

    int ans = 0;
    double min_diff = 1e9;
    for (int i = 0; i < N; ++i) {
        // Calculate average temperature at place i
        double temp = T - H[i] * 0.006;
        double diff = abs(temp - A);
        if (diff < min_diff) {
            min_diff = diff;
            ans = i;
        }
    }
    // Output 1-based index
    cout << ans + 1 << endl;
    return 0;
}

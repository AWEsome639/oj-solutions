#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    vector<int> d(N);
    for (int i = 0; i < N; ++i) {
        cin >> d[i];
    }
    // Calculate the sum of all d_i
    long long total = 0;
    for (int i = 0; i < N; ++i) {
        total += d[i];
    }
    // Calculate the sum of all d_i^2
    long long sum_sq = 0;
    for (int i = 0; i < N; ++i) {
        sum_sq += 1LL * d[i] * d[i];
    }
    // The answer is (total^2 - sum_sq) / 2
    long long ans = (total * total - sum_sq) / 2;
    cout << ans << endl;
    return 0;
}

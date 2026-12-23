#include <bits/stdc++.h>
using namespace std;

// Function to compute the sum of absolute differences of all distinct pairs
// For sorted array a[0..n-1], the sum is:
// sum_{i=0}^{n-1} a[i] * (2*i - n + 1)
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        vector<long long> a(N);
        for (int i = 0; i < N; ++i) {
            cin >> a[i];
        }
        long long res = 0;
        long long prefix = 0;
        for (int i = 0; i < N; ++i) {
            // For each a[i], it will be subtracted by all previous elements
            // and added to all next elements
            // So, total contribution: a[i] * i - sum_{j=0}^{i-1} a[j]
            res += a[i] * i - prefix;
            prefix += a[i];
        }
        cout << res << '\n';
    }
    return 0;
}

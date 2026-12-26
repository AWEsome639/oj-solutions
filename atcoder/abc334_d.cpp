#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Read N and Q
    int N, Q;
    cin >> N >> Q;

    vector<long long> R(N);
    for (int i = 0; i < N; ++i) {
        cin >> R[i];
    }

    // Sort R to minimize total reindeer used for more sleighs
    sort(R.begin(), R.end());

    // Compute prefix sums for R
    vector<long long> prefix(N + 1, 0); // prefix[0] = 0
    for (int i = 0; i < N; ++i) {
        prefix[i + 1] = prefix[i] + R[i];
    }

    // Process each query
    for (int qi = 0; qi < Q; ++qi) {
        long long X;
        cin >> X;

        // Binary search: find max k such that prefix[k] <= X
        int left = 0, right = N;
        while (left < right) {
            int mid = (left + right + 1) / 2;
            if (prefix[mid] <= X) {
                left = mid;
            } else {
                right = mid - 1;
            }
        }
        cout << left << '\n';
    }

    return 0;
}

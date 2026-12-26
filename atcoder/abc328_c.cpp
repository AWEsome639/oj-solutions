#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;
    string S;
    cin >> S;

    // Precompute prefix sums of adjacent equal letters
    // sum[i]: number of adjacent equal pairs in S[0..i-1]
    vector<int> sum(N + 1, 0); // sum[0] = 0
    for (int i = 1; i < N; ++i) {
        sum[i + 1] = sum[i] + (S[i] == S[i - 1] ? 1 : 0);
    }

    // Answer queries
    for (int qi = 0; qi < Q; ++qi) {
        int l, r;
        cin >> l >> r;
        // l and r are 1-based, sum is 0-based
        // The number of pairs is sum[r] - sum[l]
        cout << (sum[r] - sum[l]) << '\n';
    }

    return 0;
}

#include <bits/stdc++.h>
// Longest Common Subsequence (LCS) DP solution
// No GCC builtins, no boost, pure C++14

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<int> A(n), B(m);
    for (int &x : A) cin >> x;
    for (int &x : B) cin >> x;

    // Use two rows to save space
    vector<int> prev(m + 1, 0), curr(m + 1, 0);

    for (int i = 1; i <= n; ++i) {
        // swap prev and curr
        swap(prev, curr);
        for (int j = 1; j <= m; ++j) {
            if (A[i - 1] == B[j - 1]) {
                curr[j] = prev[j - 1] + 1;
            } else {
                curr[j] = max(prev[j], curr[j - 1]);
            }
        }
    }

    cout << curr[m] << '\n';
    return 0;
}

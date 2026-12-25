#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input
    int N, M, Q;
    cin >> N >> M >> Q;
    vector<int> a(Q), b(Q), c(Q), d(Q);
    for (int i = 0; i < Q; ++i) {
        cin >> a[i] >> b[i] >> c[i] >> d[i];
        --a[i]; // Convert to 0-based index
        --b[i];
    }

    int ans = 0;
    vector<int> A(N);

    // Generate all non-decreasing sequences A of length N, 1 <= A_i <= M
    // Use recursion or iterative method
    function<void(int, int)> dfs = [&](int pos, int prev) {
        if (pos == N) {
            // Calculate score
            int score = 0;
            for (int i = 0; i < Q; ++i) {
                if (A[b[i]] - A[a[i]] == c[i]) {
                    score += d[i];
                }
            }
            ans = max(ans, score);
            return;
        }
        for (int val = prev; val <= M; ++val) {
            A[pos] = val;
            dfs(pos + 1, val);
        }
    };

    dfs(0, 1);

    cout << ans << endl;
    return 0;
}

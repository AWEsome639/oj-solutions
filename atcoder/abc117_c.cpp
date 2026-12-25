#include <bits/stdc++.h>
using namespace std;

// This function computes the minimal total distance to cover all targets
// with N pieces, by assigning each piece to a contiguous segment of targets.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;
    vector<int> X(M);
    for (int i = 0; i < M; ++i) {
        cin >> X[i];
    }

    // If there are more pieces than targets, each piece can cover one target with 0 moves.
    if (N >= M) {
        cout << 0 << '\n';
        return 0;
    }

    // Sort the target positions.
    sort(X.begin(), X.end());

    // Compute the gaps between consecutive targets.
    vector<int> gaps;
    for (int i = 1; i < M; ++i) {
        gaps.push_back(X[i] - X[i-1]);
    }

    // To minimize the total moves, we can "cut" the M targets into N groups,
    // by removing the N-1 largest gaps. The sum of the remaining gaps is the answer.
    sort(gaps.rbegin(), gaps.rend());

    long long ans = 0;
    for (int i = N-1; i < (int)gaps.size(); ++i) {
        ans += gaps[i];
    }

    cout << ans << '\n';
    return 0;
}

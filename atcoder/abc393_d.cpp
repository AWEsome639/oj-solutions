#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    string S;
    cin >> N >> S;

    vector<int> ones;
    for (int i = 0; i < N; i++) {
        if (S[i] == '1') ones.push_back(i);
    }

    int m = (int)ones.size();
    // If we gather all 1s into a contiguous block starting at position p,
    // the cost is sum |ones[i] - (p + i)|.
    // This is minimized when p + i is the median of the shifted positions.
    // Equivalently, let target[i] = ones[i] - i, then we want to choose p
    // minimizing sum |target[i] - p|, so p = median of target.
    vector<long long> target(m);
    for (int i = 0; i < m; i++) {
        target[i] = (long long)ones[i] - i;
    }

    // Find median of target
    vector<long long> sorted_target = target;
    sort(sorted_target.begin(), sorted_target.end());
    long long median = sorted_target[m / 2];

    long long ans = 0;
    for (int i = 0; i < m; i++) {
        ans += abs(target[i] - median);
    }

    cout << ans << "\n";
    return 0;
}

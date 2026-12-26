#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long long T;
    cin >> N >> T;
    string S;
    cin >> S;
    vector<long long> X(N);
    for (int i = 0; i < N; i++) {
        cin >> X[i];
    }

    // Ants move for T + 0.1 time units. Since all X_i are integers and speeds
    // are 1, a meeting time is (X_j - X_i) / 2 for a pair moving toward each
    // other. The extra 0.1 ensures that a meeting exactly at time T is counted.
    // So we need meeting time <= T, i.e. X_j - X_i <= 2*T.

    // Sort ants by coordinate, keeping their directions.
    vector<pair<long long, char>> ants(N);
    for (int i = 0; i < N; i++) {
        ants[i] = {X[i], S[i]};
    }
    sort(ants.begin(), ants.end());

    // After sorting, a pair (i, j) with i < j (in sorted order) passes each
    // other iff ants[i] faces right (1) and ants[j] faces left (0), and
    // X_j - X_i <= 2*T.

    // Count pairs (i, j) with i < j, ants[i].second == '1', ants[j].second == '0',
    // and ants[j].first - ants[i].first <= 2*T.

    // Use a Fenwick tree (BIT) over sorted positions to count, for each right-facing
    // ant at position p, the number of left-facing ants at positions in [p, p + 2*T]
    // that come after it. Actually, we iterate over left-facing ants and count
    // right-facing ants before them within distance 2*T.

    // Let's do: for each ant j with direction '0' (left), count the number of
    // ants i < j with direction '1' (right) and X_j - X_i <= 2*T, i.e.
    // X_i >= X_j - 2*T.

    // We'll sweep from left to right, maintaining a BIT over indices of
    // right-facing ants seen so far. For each left-facing ant at index j,
    // we need the count of right-facing ants with index in [lo, j-1] where
    // lo is the smallest index with X[lo] >= X[j] - 2*T.

    // Since positions are sorted, we can binary search for lo.

    // BIT over N positions (0-indexed internally, 1-indexed in BIT).
    vector<int> bit(N + 1, 0);
    auto bit_add = [&](int idx, int val) {
        for (idx++; idx <= N; idx += idx & (-idx)) {
            bit[idx] += val;
        }
    };
    auto bit_sum = [&](int idx) {
        int s = 0;
        for (idx++; idx > 0; idx -= idx & (-idx)) {
            s += bit[idx];
        }
        return s;
    };

    long long ans = 0;
    long long limit = 2 * T;

    for (int j = 0; j < N; j++) {
        if (ants[j].second == '0') {
            // Find smallest index lo such that X[lo] >= X[j] - limit.
            long long target = ants[j].first - limit;
            int lo = lower_bound(ants.begin(), ants.end(), make_pair(target, (char)0)) - ants.begin();
            // Count right-facing ants in [lo, j-1].
            if (lo <= j - 1) {
                int cnt = bit_sum(j - 1) - (lo > 0 ? bit_sum(lo - 1) : 0);
                ans += cnt;
            }
        } else {
            // Right-facing ant: add to BIT.
            bit_add(j, 1);
        }
    }

    cout << ans << "\n";
    return 0;
}

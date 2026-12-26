#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    // Read W, H
    int W, H;
    cin >> W >> H;

    // Read N
    int N;
    cin >> N;

    vector<pair<int, int>> strawberries(N);
    for (int i = 0; i < N; ++i) {
        int p, q;
        cin >> p >> q;
        strawberries[i] = {p, q};
    }

    // Read A and a_1..a_A
    int A;
    cin >> A;
    vector<int> a(A);
    for (int i = 0; i < A; ++i) cin >> a[i];

    // Read B and b_1..b_B
    int B;
    cin >> B;
    vector<int> b(B);
    for (int i = 0; i < B; ++i) cin >> b[i];

    // For binary search, sort a and b
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());

    // Map from (x_idx, y_idx) to count of strawberries in that piece
    map<pair<int, int>, int> cnt;

    for (int i = 0; i < N; ++i) {
        int px = strawberries[i].first;
        int py = strawberries[i].second;
        // Find x_idx: number of a_j < px
        int x_idx = lower_bound(a.begin(), a.end(), px) - a.begin();
        // Find y_idx: number of b_j < py
        int y_idx = lower_bound(b.begin(), b.end(), py) - b.begin();
        cnt[{x_idx, y_idx}]++;
    }

    // The total number of pieces is (A+1)*(B+1)
    long long total_pieces = 1LL * (A + 1) * (B + 1);

    // Find min and max
    int min_cnt = INT_MAX, max_cnt = 0;
    // The number of pieces with at least one strawberry
    int pieces_with_strawberry = cnt.size();

    // For all pieces with at least one strawberry
    for (auto &kv : cnt) {
        min_cnt = min(min_cnt, kv.second);
        max_cnt = max(max_cnt, kv.second);
    }

    // If there are pieces with zero strawberries, min_cnt should be 0
    if ((long long)pieces_with_strawberry < total_pieces) min_cnt = 0;

    cout << min_cnt << " " << max_cnt << "\n";
    return 0;
}

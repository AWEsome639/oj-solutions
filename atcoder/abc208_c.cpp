#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(0);

    // Read input
    int N;
    long long K;
    cin >> N >> K;
    vector<pair<int, int>> id_idx(N); // (ID, original index)
    for (int i = 0; i < N; ++i) {
        int a;
        cin >> a;
        id_idx[i] = {a, i};
    }

    // Sort by ID
    sort(id_idx.begin(), id_idx.end());

    // Each citizen gets at least K / N pieces
    long long base = K / N;
    long long rem = K % N;

    // Prepare answer
    vector<long long> ans(N, base);

    // The citizens with the smallest rem IDs get one more
    for (int i = 0; i < rem; ++i) {
        int orig_idx = id_idx[i].second;
        ans[orig_idx]++;
    }

    // Output
    for (int i = 0; i < N; ++i) {
        cout << ans[i] << '\n';
    }

    return 0;
}

#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;

    // Store conditions: each is a pair (A, B)
    vector<pair<int, int>> conditions(M);
    for (int i = 0; i < M; ++i) {
        int A, B;
        cin >> A >> B;
        --A; --B; // 0-based indexing
        conditions[i] = {A, B};
    }

    int K;
    cin >> K;

    // For each person, store their two choices (C, D)
    vector<pair<int, int>> choices(K);
    for (int i = 0; i < K; ++i) {
        int C, D;
        cin >> C >> D;
        --C; --D; // 0-based indexing
        choices[i] = {C, D};
    }

    int ans = 0;

    // Try all 2^K possible choices
    for (int mask = 0; mask < (1 << K); ++mask) {
        // dishes[i] == true if there is at least one ball on dish i
        vector<bool> dishes(N, false);
        for (int i = 0; i < K; ++i) {
            // If bit i is 0, choose C_i; if 1, choose D_i
            if (mask & (1 << i)) {
                dishes[choices[i].second] = true;
            } else {
                dishes[choices[i].first] = true;
            }
        }
        // Count satisfied conditions
        int cnt = 0;
        for (int i = 0; i < M; ++i) {
            int a = conditions[i].first;
            int b = conditions[i].second;
            if (dishes[a] && dishes[b]) ++cnt;
        }
        ans = max(ans, cnt);
    }

    cout << ans << '\n';
    return 0;
}

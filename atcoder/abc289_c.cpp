#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;

    // Each set as a bitmask of N bits
    vector<int> sets(M, 0);
    for (int i = 0; i < M; ++i) {
        int C;
        cin >> C;
        int mask = 0;
        for (int j = 0; j < C; ++j) {
            int a;
            cin >> a;
            // Set bit (a-1)
            mask |= (1 << (a - 1));
        }
        sets[i] = mask;
    }

    int full = (1 << N) - 1; // All elements from 1 to N are covered
    int ans = 0;

    // Enumerate all non-empty subsets of the M sets
    for (int s = 1; s < (1 << M); ++s) {
        int cover = 0;
        for (int i = 0; i < M; ++i) {
            if (s & (1 << i)) {
                cover |= sets[i];
            }
        }
        if (cover == full) {
            ++ans;
        }
    }

    cout << ans << '\n';
    return 0;
}

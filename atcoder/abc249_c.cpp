#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, K;
    cin >> N >> K;
    vector<int> masks(N); // Each string as a 26-bit mask

    // Read strings and convert to bitmask
    for (int i = 0; i < N; ++i) {
        string s;
        cin >> s;
        int mask = 0;
        for (char c : s) {
            mask |= 1 << (c - 'a');
        }
        masks[i] = mask;
    }

    int ans = 0;
    // Enumerate all non-empty subsets of strings
    for (int subset = 1; subset < (1 << N); ++subset) {
        vector<int> cnt(26, 0); // Count for each letter
        for (int i = 0; i < N; ++i) {
            if (subset & (1 << i)) {
                for (int j = 0; j < 26; ++j) {
                    if (masks[i] & (1 << j)) {
                        cnt[j]++;
                    }
                }
            }
        }
        // Count letters that appear in exactly K of the chosen strings
        int cur = 0;
        for (int j = 0; j < 26; ++j) {
            if (cnt[j] == K) cur++;
        }
        ans = max(ans, cur);
    }

    cout << ans << '\n';
    return 0;
}

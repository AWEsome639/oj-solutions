#include <bits/stdc++.h>
using namespace std;

// This program solves the pet adoption problem as described.
// We use multiset to maintain the current waiting pets or adopters.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    // Use multiset to store current waiting pets or adopters
    multiset<int> s;
    // 0: currently waiting pets; 1: currently waiting adopters
    int state = -1; // -1: empty, 0: pets, 1: adopters

    long long ans = 0;
    const int MOD = 1000000;

    for (int i = 0; i < n; ++i) {
        int type, val;
        cin >> type >> val;
        if (state == -1) {
            // First arrival, just insert
            s.insert(val);
            state = type;
        } else if (state == type) {
            // Same type, just insert
            s.insert(val);
        } else {
            // Matching happens
            // Find the closest value in s to val
            auto it = s.lower_bound(val);
            int chosen;
            if (it == s.end()) {
                // All elements < val, pick the largest
                --it;
                chosen = *it;
            } else if (it == s.begin()) {
                // All elements >= val, pick the smallest
                chosen = *it;
            } else {
                // Compare *it and *(prev(it))
                int high = *it;
                int low = *prev(it);
                if (abs(high - val) < abs(low - val)) {
                    chosen = high;
                } else {
                    chosen = low;
                }
            }
            ans = (ans + abs((long long)chosen - val)) % MOD;
            s.erase(s.find(chosen));
            if (s.empty()) {
                state = -1;
            }
        }
    }
    cout << ans % MOD << '\n';
    return 0;
}

#include <bits/stdc++.h>
using namespace std;

// Brute-force all subsets (since 8 friends, 2^8 = 256)
// For each subset, check if any forbidden pair is both present

int main() {
    // Read contributions
    int money[8];
    for (int i = 0; i < 8; ++i) cin >> money[i];

    // Read forbidden pairs
    int P;
    cin >> P;
    // conflict[i] is a bitmask: bit j set if i and j cannot both go
    int conflict[8] = {};
    for (int i = 0; i < P; ++i) {
        int a, b;
        cin >> a >> b;
        --a; --b; // 0-based
        conflict[a] |= (1 << b);
        conflict[b] |= (1 << a);
    }

    int ans = 0;
    // Try all subsets
    for (int mask = 0; mask < (1 << 8); ++mask) {
        bool ok = true;
        for (int i = 0; i < 8; ++i) {
            if (mask & (1 << i)) {
                // If any conflicting friend also in mask, not ok
                if (conflict[i] & mask) {
                    ok = false;
                    break;
                }
            }
        }
        if (ok) {
            int sum = 0;
            for (int i = 0; i < 8; ++i)
                if (mask & (1 << i)) sum += money[i];
            ans = max(ans, sum);
        }
    }
    cout << ans << endl;
    return 0;
}

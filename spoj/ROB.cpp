#include <bits/stdc++.h>
// ROB - Robbery
// For each test case, distribute n coins among k bandits as per the rules.

using namespace std;

typedef long long ll;

// Function to compute S(R) = k^2*R*(R-1)/2 + R*k*(k+1)/2
ll total_coins_in_full_cycles(ll k, ll R) {
    // k^2*R*(R-1)/2 + R*k*(k+1)/2
    ll term1 = k * k * R * (R - 1) / 2;
    ll term2 = R * k * (k + 1) / 2;
    return term1 + term2;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int t;
    cin >> t;
    while (t--) {
        ll n;
        int k;
        cin >> n >> k;

        // Binary search for max R such that S(R) <= n
        ll left = 0, right = 2e5, R = 0;
        while (left <= right) {
            ll mid = (left + right) / 2;
            ll s = total_coins_in_full_cycles(k, mid);
            if (s <= n) {
                R = mid;
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }

        // Coins each bandit got in full cycles
        vector<ll> ans(k, 0);
        // For bandit i (0-based), in R full cycles:
        // Each cycle, bandit i gets amount: k*(r-1) + (i+1), r=1..R
        // Sum over r: sum_{r=1}^R [k*(r-1) + (i+1)] = k*sum_{r=1}^R (r-1) + R*(i+1)
        // sum_{r=1}^R (r-1) = R*(R-1)/2
        for (int i = 0; i < k; ++i) {
            ans[i] = k * R * (R - 1) / 2 + R * (i + 1);
        }

        ll used = total_coins_in_full_cycles(k, R);
        ll rem = n - used;

        // Partial cycle
        for (int i = 0; i < k && rem > 0; ++i) {
            ll due = R * k + (i + 1);
            ll take = min(rem, due);
            ans[i] += take;
            rem -= take;
        }

        for (int i = 0; i < k; ++i) {
            cout << ans[i] << (i + 1 == k ? '\n' : ' ');
        }
    }
    return 0;
}

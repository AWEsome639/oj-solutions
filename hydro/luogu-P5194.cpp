#include <bits/stdc++.h>
using namespace std;

static long long cap;
static long long ans;
static vector<long long> w;
static vector<long long> pref; // pref[i] = sum of w[0..i]

// Search from the largest remaining weight to the smallest.
static void dfs(int idx, long long sum) {
    if (sum > cap) return;

    if (idx < 0) {
        ans = max(ans, sum);
        return;
    }

    // If all remaining weights fit, taking all of them is optimal.
    if (sum + pref[idx] <= cap) {
        ans = max(ans, sum + pref[idx]);
        return;
    }

    // Even taking all remaining weights cannot improve the answer.
    if (sum + pref[idx] <= ans) return;

    // Try taking the current weight first.
    dfs(idx - 1, sum + w[idx]);

    // Then try skipping it.
    dfs(idx - 1, sum);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n >> cap;

    w.reserve(n);
    for (int i = 0; i < n; ++i) {
        long long x;
        cin >> x;

        // A weight larger than the capacity can never be used.
        if (x <= cap) {
            w.push_back(x);
        }
    }

    int m = (int)w.size();
    pref.assign(m, 0);

    for (int i = 0; i < m; ++i) {
        pref[i] = w[i];
        if (i > 0) pref[i] += pref[i - 1];
    }

    ans = 0;
    if (m > 0) {
        dfs(m - 1, 0);
    }

    cout << ans << '\n';
    return 0;
}

#include <bits/stdc++.h>
using namespace std;

// Precompute factorials up to 20!
long long fact[21];

// Compute the rank of permutation p (0-based) using factorial number system
long long perm_rank(const vector<int>& p) {
    int n = p.size();
    vector<int> used(n + 1, 0); // 1..n
    long long rank = 0;
    for (int i = 0; i < n; ++i) {
        int cnt = 0;
        for (int j = 1; j < p[i]; ++j) {
            if (!used[j]) ++cnt;
        }
        rank += cnt * fact[n - i - 1];
        used[p[i]] = 1;
    }
    return rank;
}

// Unrank: given rank in [0, n!-1], return the corresponding permutation of 1..n
vector<int> perm_unrank(int n, long long rank) {
    vector<int> res;
    vector<int> nums;
    for (int i = 1; i <= n; ++i) nums.push_back(i);
    for (int i = n; i >= 1; --i) {
        long long f = fact[i - 1];
        int idx = rank / f;
        res.push_back(nums[idx]);
        nums.erase(nums.begin() + idx);
        rank %= f;
    }
    return res;
}

int main() {
    // Precompute factorials
    fact[0] = 1;
    for (int i = 1; i <= 20; ++i) fact[i] = fact[i - 1] * i;

    int t;
    cin >> t;
    while (t--) {
        int n;
        long long k;
        cin >> n >> k;
        vector<int> p(n);
        for (int i = 0; i < n; ++i) cin >> p[i];
        long long r = perm_rank(p);
        long long total = fact[n];
        long long new_rank = (r + k) % total;
        vector<int> ans = perm_unrank(n, new_rank);
        for (int i = 0; i < n; ++i) {
            if (i) cout << ' ';
            cout << ans[i];
        }
        cout << '\n';
    }
    return 0;
}

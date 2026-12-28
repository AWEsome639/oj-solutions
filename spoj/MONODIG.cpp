#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;

    vector<int> Ks(T);
    vector<vector<int>> queries(T);
    for (int i = 0; i < T; ++i) {
        cin >> Ks[i];
        int n;
        cin >> n;
        queries[i].resize(n);
        for (int j = 0; j < n; ++j) cin >> queries[i][j];
    }

    // Precompute for each distinct K
    map<int, vector<unordered_set<long long>>> dp_all;
    for (int i = 0; i < T; ++i) {
        int K = Ks[i];
        if (dp_all.find(K) != dp_all.end()) continue;

        vector<unordered_set<long long>> dp(9);
        // base numbers
        long long rep = 0;
        for (int c = 1; c <= 8; ++c) {
            rep = rep * 10 + K;
            dp[c].insert(rep);
        }

        // combine
        for (int c = 2; c <= 8; ++c) {
            for (int c1 = 1; c1 <= c/2; ++c1) {
                int c2 = c - c1;
                if (c1 > c2) continue;
                for (long long a : dp[c1]) {
                    for (long long b : dp[c2]) {
                        // a+b, a*b
                        dp[c].insert(a + b);
                        dp[c].insert(a * b);
                        // a-b, b-a
                        dp[c].insert(a - b);
                        dp[c].insert(b - a);
                        // division
                        if (b != 0 && a % b == 0) dp[c].insert(a / b);
                        if (a != 0 && b % a == 0) dp[c].insert(b / a);
                    }
                }
            }
        }
        dp_all[K] = move(dp);
    }

    // Answer queries
    for (int i = 0; i < T; ++i) {
        int K = Ks[i];
        const auto& dp = dp_all[K];
        for (int x : queries[i]) {
            bool found = false;
            for (int c = 1; c <= 8; ++c) {
                if (dp[c].find(x) != dp[c].end()) {
                    cout << c << "\n";
                    found = true;
                    break;
                }
            }
            if (!found) cout << "NO\n";
        }
    }

    return 0;
}
